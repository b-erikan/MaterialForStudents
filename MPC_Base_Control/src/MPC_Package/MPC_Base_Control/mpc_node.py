import casadi as ca
import numpy as np
import pandas as pd
import rclpy
from rclpy.node import Node
from nav_msgs.msg import Odometry
from base_com.msg import BaseWheelVel # Ensure this package is in your workspace

class WheelMPCNode(Node):
    def __init__(self):
        super().__init__('wheel_mpc_controller')
        
        # --- Robot Physical Constants ---
        self.Lx = 0.65
        self.Ly = 0.65
        self.Rw = 0.125
        self.max_wheel_speed = 15.0 # rad/s
        
        # --- MPC Parameters ---
        self.N = 20          
        self.dt = 0.1        
        self.v_cruise = 0.2  # 0.2 m/s as requested
        self.u_max = 0.5     
        self.w_max = 1.0     
        
        # --- ROS Setup ---
        self.wheel_pub = self.create_publisher(BaseWheelVel, "robot_wheel_command", 10)
        self.odom_sub = self.create_subscription(Odometry, "/odometry/filtered", self.odom_callback, 10)
        
        # State: [x, y, theta]
        self.curr_x = 0.0
        self.curr_y = 0.0
        self.curr_theta = 0.0
        
        self.setup_mpc()
        self.load_path()
        
        # Main Timer (matches MPC dt)
        self.timer = self.create_timer(self.dt, self.control_loop)
        self.path_idx = 0

    def setup_mpc(self):
        opti = ca.Opti()
        
        # State and Control Symbols
        x = opti.variable(3, self.N + 1)
        u = opti.variable(3, self.N) # [vx, vy, wz]
        
        p_start = opti.parameter(3)
        p_ref = opti.parameter(3, self.N + 1)
        
        # Weights
        Q = ca.diag([150, 150, 100])
        R = ca.diag([1, 1, 1])
        W_heading = 60 # Alignment weight

        # Objective Function
        obj = 0
        for k in range(self.N):
            # Error tracking
            err = x[:, k] - p_ref[:, k]
            obj += ca.mtimes([err.T, Q, err])
            obj += ca.mtimes([u[:, k].T, R, u[:, k]])
            
            # Heading Alignment: Encourage robot to face travel direction
            # atan2(dy, dx) compared to current theta
            move_angle = ca.atan2(x[1, k+1] - x[1, k], x[0, k+1] - x[0, k])
            obj += W_heading * (1 - ca.cos(x[2, k] - move_angle))

        opti.minimize(obj)

        # Dynamics Constraints (World Frame)
        for k in range(self.N):
            theta_k = x[2, k]
            # Rotation matrix body to world
            dx = (ca.cos(theta_k)*u[0, k] - ca.sin(theta_k)*u[1, k]) * self.dt
            dy = (ca.sin(theta_k)*u[0, k] + ca.cos(theta_k)*u[1, k]) * self.dt
            dtheta = u[2, k] * self.dt
            
            opti.subject_to(x[0, k+1] == x[0, k] + dx)
            opti.subject_to(x[1, k+1] == x[1, k] + dy)
            opti.subject_to(x[2, k+1] == x[2, k] + dtheta)

        # Initial Condition
        opti.subject_to(x[:, 0] == p_start)

        # Actuator Limits
        opti.subject_to(opti.bounded(-self.u_max, u[0:2, :], self.u_max))
        opti.subject_to(opti.bounded(-self.w_max, u[2, :], self.w_max))

        opts = {"ipopt.print_level": 0, "print_time": 0, "ipopt.tol": 1e-3}
        opti.solver('ipopt', opts)
        
        self.opti = opti
        self.u = u
        self.x = x
        self.p_start = p_start
        self.p_ref = p_ref

    def load_path(self):
        path = "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/Path_Files/Ahmet_path.csv"
        df = pd.read_csv(path)
        raw_pts = df[['X', 'Y', 'Angle']].values
        
        self.full_path = []
        for i in range(len(raw_pts)-1):
            p1, p2 = raw_pts[i], raw_pts[i+1]
            dist = np.linalg.norm(p2[:2] - p1[:2])
            steps = int(max(dist / (self.v_cruise * self.dt), 1))
            
            for s in range(steps):
                alpha = s / steps
                self.full_path.append(p1 + alpha * (p2 - p1))
        
        self.full_path = np.array(self.full_path).T

    def odom_callback(self, msg):
        self.curr_x = msg.pose.pose.position.x
        self.curr_y = msg.pose.pose.position.y
        q = msg.pose.pose.orientation
        # Yaw from Quaternion
        self.curr_theta = np.arctan2(2.0*(q.w*q.z + q.x*q.y), 1.0 - 2.0*(q.y*q.y + q.z*q.z))

    def compute_wheel_speeds(self, vx, vy, wz):
        # Inverse Kinematics for Mecanum Wheel[cite: 1]
        w1 = (vx - vy - (self.Lx + self.Ly) * wz) / self.Rw
        w2 = (vx + vy + (self.Lx + self.Ly) * wz) / self.Rw
        w3 = (vx + vy - (self.Lx + self.Ly) * wz) / self.Rw
        w4 = (vx - vy + (self.Lx + self.Ly) * wz) / self.Rw
        
        # Scaling if limit exceeded[cite: 1]
        speeds = np.array([w1, w2, w3, w4])
        max_curr = np.max(np.abs(speeds))
        if max_curr > self.max_wheel_speed:
            speeds = (speeds / max_curr) * self.max_wheel_speed
            
        return speeds

    def control_loop(self):
        if self.path_idx >= self.full_path.shape[1]:
            self.publish_wheels(0.0, 0.0, 0.0, 0.0)
            return

        # Prepare horizon reference
        end = min(self.path_idx + self.N + 1, self.full_path.shape[1])
        ref = self.full_path[:, self.path_idx:end]
        if ref.shape[1] < self.N + 1:
            padding = np.tile(ref[:, -1:], (1, (self.N + 1) - ref.shape[1]))
            ref = np.hstack([ref, padding])

        # Solve MPC
        self.opti.set_value(self.p_start, [self.curr_x, self.curr_y, self.curr_theta])
        self.opti.set_value(self.p_ref, ref)
        
        try:
            sol = self.opti.solve()
            u_opt = sol.value(self.u)[:, 0]
            
            # Convert Body Velocities to Wheel Speeds[cite: 1]
            w_speeds = self.compute_wheel_speeds(u_opt[0], u_opt[1], u_opt[2])
            self.publish_wheels(*w_speeds)
            self.path_idx += 1
        except:
            self.get_logger().error("MPC Solve Failed")
            self.publish_wheels(0.0, 0.0, 0.0, 0.0)

    def publish_wheels(self, w1, w2, w3, w4):
        msg = BaseWheelVel()
        msg.w1, msg.w2, msg.w3, msg.w4 = w1, w2, w3, w4
        self.wheel_pub.publish(msg)

def main():
    rclpy.init()
    node = WheelMPCNode()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()