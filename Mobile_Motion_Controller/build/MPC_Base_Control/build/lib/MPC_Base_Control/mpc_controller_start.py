import casadi as ca
import numpy as np
import rclpy
from rclpy.node import Node
from nav_msgs.msg import Odometry
from base_com.msg import BaseWheelVel


class WheelMPCNode(Node):
    def __init__(self):
        super().__init__('MPC_Base_Control')

        # --- Robot parameters ---
        self.Lx = 0.65
        self.Ly = 0.65
        self.Rw = 0.125
        self.max_wheel_speed = 15.0

        # --- MPC parameters ---
        self.N = 20
        self.dt = 0.1
        self.v_cruise = 0.2
        self.u_max = 0.5
        self.w_max = 1.0

        # --- ROS ---
        self.wheel_pub = self.create_publisher(BaseWheelVel, "robot_wheel_command", 10)
        self.odom_sub = self.create_subscription(
            Odometry, "/odometry/filtered", self.odom_callback, 10
        )

        self.curr_x = 0.0
        self.curr_y = 0.0
        self.curr_theta = 0.0

        self.setup_mpc()
        self.load_path()

        self.timer = self.create_timer(self.dt, self.control_loop)
        self.path_idx = 0

    # ---------------- MPC SETUP ----------------
    def setup_mpc(self):
        opti = ca.Opti()

        x = opti.variable(3, self.N + 1)
        u = opti.variable(3, self.N)

        p_start = opti.parameter(3)
        p_ref = opti.parameter(3, self.N + 1)

        Q = ca.diag([150, 150, 100])
        R = ca.diag([1, 1, 1])
        W_heading = 40

        obj = 0

        for k in range(self.N):
            # tracking cost
            err = x[:, k] - p_ref[:, k]
            obj += ca.mtimes([err.T, Q, err])
            obj += ca.mtimes([u[:, k].T, R, u[:, k]])

            # stable heading tracking (FIXED)
            obj += W_heading * (1 - ca.cos(x[2, k] - p_ref[2, k]))

        opti.minimize(obj)

        # dynamics
        for k in range(self.N):
            th = x[2, k]

            dx = (ca.cos(th) * u[0, k] - ca.sin(th) * u[1, k]) * self.dt
            dy = (ca.sin(th) * u[0, k] + ca.cos(th) * u[1, k]) * self.dt
            dth = u[2, k] * self.dt

            opti.subject_to(x[0, k+1] == x[0, k] + dx)
            opti.subject_to(x[1, k+1] == x[1, k] + dy)
            opti.subject_to(x[2, k+1] == x[2, k] + dth)

        opti.subject_to(x[:, 0] == p_start)

        opti.subject_to(opti.bounded(-self.u_max, u[0:2, :], self.u_max))
        opti.subject_to(opti.bounded(-self.w_max, u[2, :], self.w_max))

        opti.set_initial(x, 0)
        opti.set_initial(u, 0)

        opts = {
            "ipopt.print_level": 0,
            "print_time": 0,
            "ipopt.tol": 1e-3
        }

        opti.solver('ipopt', opts)

        self.opti = opti
        self.x = x
        self.u = u
        self.p_start = p_start
        self.p_ref = p_ref

    # ---------------- PATH LOADING ----------------
    def load_path(self):
        path = "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/Path_Files/Ahmet_path.csv"

        raw_pts = np.loadtxt(path, delimiter=",", skiprows=1)

        self.full_path = []

        for i in range(len(raw_pts) - 1):
            p1, p2 = raw_pts[i], raw_pts[i + 1]

            dist = np.linalg.norm(p2[:2] - p1[:2])
            steps = max(int(dist / (self.v_cruise * self.dt)), 1)

            for s in range(steps):
                alpha = s / steps

                # position interpolation
                xy = (1 - alpha) * p1[:2] + alpha * p2[:2]

                # safe angle interpolation (FIXED WRAP)
                dtheta = np.arctan2(np.sin(p2[2] - p1[2]),
                                    np.cos(p2[2] - p1[2]))
                theta = p1[2] + alpha * dtheta

                self.full_path.append([xy[0], xy[1], theta])

        self.full_path = np.array(self.full_path).T

        assert np.all(np.isfinite(self.full_path)), "Trajectory contains NaN/Inf"

    # ---------------- ODOM ----------------
    def odom_callback(self, msg):
        self.curr_x = msg.pose.pose.position.x
        self.curr_y = msg.pose.pose.position.x

        q = msg.pose.pose.orientation
        self.curr_theta = np.arctan2(
            2.0 * (q.w * q.z + q.x * q.y),
            1.0 - 2.0 * (q.y * q.y + q.z * q.z)
        )

    # ---------------- WHEELS ----------------
    def compute_wheel_speeds(self, vx, vy, wz):
        w1 = (vx - vy - (self.Lx + self.Ly) * wz) / self.Rw
        w2 = (vx + vy + (self.Lx + self.Ly) * wz) / self.Rw
        w3 = (vx + vy - (self.Lx + self.Ly) * wz) / self.Rw
        w4 = (vx - vy + (self.Lx + self.Ly) * wz) / self.Rw

        w = np.array([w1, w2, w3, w4])

        max_w = np.max(np.abs(w))
        if max_w > self.max_wheel_speed:
            w = (w / max_w) * self.max_wheel_speed

        return w

    # ---------------- CONTROL LOOP ----------------
    def control_loop(self):
        if self.path_idx >= self.full_path.shape[1]:
            self.publish_wheels(0, 0, 0, 0)
            return

        end = min(self.path_idx + self.N + 1, self.full_path.shape[1])
        ref = self.full_path[:, self.path_idx:end]

        if ref.shape[1] < self.N + 1:
            pad = np.tile(ref[:, -1:], (1, self.N + 1 - ref.shape[1]))
            ref = np.hstack([ref, pad])

        self.opti.set_value(self.p_start,
                            [self.curr_x, self.curr_y, self.curr_theta])
        self.opti.set_value(self.p_ref, ref)

        try:
            sol = self.opti.solve()
            u_opt = sol.value(self.u)[:, 0]

            w = self.compute_wheel_speeds(u_opt[0], u_opt[1], u_opt[2])
            self.publish_wheels(*w)

            self.path_idx += 1

        except Exception as e:
            self.get_logger().error(f"MPC Solve Failed: {e}")
            self.publish_wheels(0, 0, 0, 0)

    def publish_wheels(self, w1, w2, w3, w4):
        msg = BaseWheelVel()
        msg.w1 = float(w1)
        msg.w2 = float(w2)
        msg.w3 = float(w3)
        msg.w4 = float(w4)
        self.wheel_pub.publish(msg)


def main():
    rclpy.init()
    node = WheelMPCNode()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()