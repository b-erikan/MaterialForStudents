import casadi as ca
import numpy as np
import rclpy
from rclpy.node import Node
from nav_msgs.msg import Odometry
from base_com.msg import BaseWheelVel
from visualization_msgs.msg import Marker, MarkerArray
from geometry_msgs.msg import Point
import threading
import os
import time
from tf2_ros import TransformException
from tf2_ros.buffer import Buffer
from tf2_ros.transform_listener import TransformListener
class WheelMPCNode(Node):
    def __init__(self):
        super().__init__('MPC_Base_Control')
        self.tf_buffer = Buffer()
        self.tf_listener = TransformListener(self.tf_buffer, self)
        self.map_to_odom_offset = {"x": 0.0, "y": 0.0, "theta": 0.0}
        self.Lx, self.Ly, self.Rw = 0.65, 0.65, 0.125
        self.max_wheel_speed = 30.0
        self.N, self.dt = 20, 0.1
        self.v_cruise, self.u_max, self.w_max = 0.5, 1.0, 1.0
        self.curr_x, self.curr_y, self.curr_theta = 0.0, 0.0, 0.0
        self.path_idx = 0
        self.is_active = False 
        self.odom_received = False
        self.wheel_pub = self.create_publisher(BaseWheelVel, "robot_wheel_command", 10)
        self.marker_pub = self.create_publisher(MarkerArray, "mpc_viz", 10)
        self.odom_sub = self.create_subscription(
            Odometry, "/odometry/filtered", self.odom_callback, 10
        )
        self.setup_mpc()
        self.load_path()
        self.timer = self.create_timer(self.dt, self.control_loop)
    def get_map_to_odom_transform(self):
        self.get_logger().info("Attempting to find TF: map -> odom...")
        while rclpy.ok():
            try:
                t = self.tf_buffer.lookup_transform('map', 'odom', rclpy.time.Time())
                self.map_to_odom_offset["x"] = t.transform.translation.x
                self.map_to_odom_offset["y"] = t.transform.translation.y
                q = t.transform.rotation
                self.map_to_odom_offset["theta"] = np.arctan2(
                    2.0*(q.w*q.z + q.x*q.y), 1.0-2.0*(q.y*q.y + q.z*q.z)
                )
                self.get_logger().info(f"TF Found! Offset: x={self.map_to_odom_offset['x']:.2f}, "
                                       f"y={self.map_to_odom_offset['y']:.2f}")
                return True
            except TransformException as e:
                self.get_logger().warn(f"Waiting for TF: {e}")
                time.sleep(1.0)
        return False
    def odom_callback(self, msg):
        raw_x = msg.pose.pose.position.x
        raw_y = msg.pose.pose.position.y
        q = msg.pose.pose.orientation
        raw_theta = np.arctan2(2.0*(q.w*q.z + q.x*q.y), 1.0-2.0*(q.y*q.y + q.z*q.z))
        ox, oy, oth = self.map_to_odom_offset["x"], self.map_to_odom_offset["y"], self.map_to_odom_offset["theta"]
        self.curr_x = ox + (raw_x * np.cos(oth) - raw_y * np.sin(oth))
        self.curr_y = oy + (raw_x * np.sin(oth) + raw_y * np.cos(oth))
        self.curr_theta = raw_theta + oth
        self.odom_received = True
    def setup_mpc(self):
        opti = ca.Opti()
        x = opti.variable(3, self.N + 1)
        u = opti.variable(3, self.N)
        p_start = opti.parameter(3)
        p_ref = opti.parameter(3, self.N + 1)
        Q = ca.diag([1500, 1500, 1000])
        R = ca.diag([1, 1, 1])
        obj = 0
        for k in range(self.N):
            err = x[:, k] - p_ref[:, k]
            obj += ca.mtimes([err.T, Q, err])
            obj += ca.mtimes([u[:, k].T, R, u[:, k]])
            obj += 40 * (1 - ca.cos(x[2, k] - p_ref[2, k]))
        opti.minimize(obj)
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
        opti.solver('ipopt', {"ipopt.print_level": 0, "print_time": 0, "ipopt.tol": 1e-3})
        self.opti, self.x, self.u, self.p_start, self.p_ref = opti, x, u, p_start, p_ref
    def load_path(self):
        path_file = "/home/lrs-rptu/Projects/Ahmet/Mobile_Motion_Controller/Path_Files/Ahmet_path.csv"
        if not os.path.exists(path_file):
            self.get_logger().error(f"Path file not found: {path_file}")
            self.full_path = np.array([]).reshape(3, 0)
            return
        raw_pts = np.loadtxt(path_file, delimiter=",", skiprows=1)
        temp_path = []
        for i in range(len(raw_pts) - 1):
            p1, p2 = raw_pts[i], raw_pts[i + 1]
            dist = np.linalg.norm(p2[:2] - p1[:2])
            steps = max(int(dist / (self.v_cruise * self.dt)), 1)
            for s in range(steps):
                alpha = s / steps
                xy = (1 - alpha) * p1[:2] + alpha * p2[:2]
                dtheta = np.arctan2(np.sin(p2[2] - p1[2]), np.cos(p2[2] - p1[2]))
                theta = p1[2] + alpha * dtheta
                temp_path.append([xy[0], xy[1], theta])
        self.full_path = np.array(temp_path).T
    def run_single_optimization(self):
        if self.full_path.shape[1] == 0: return
        target = self.full_path[:, self.path_idx]
        ref = np.tile(target.reshape(3, 1), (1, self.N + 1))
        self.opti.set_value(self.p_start, [self.curr_x, self.curr_y, self.curr_theta])
        self.opti.set_value(self.p_ref, ref)
        try:
            sol = self.opti.solve()
            self.publish_static_path()
            self.publish_predicted_horizon(sol.value(self.x))
        except: pass
    def control_loop(self):
        self.publish_static_path()
        if not self.is_active or self.full_path.shape[1] == 0: return
        if self.path_idx >= self.full_path.shape[1]:
            self.publish_wheels(0, 0, 0, 0)
            self.is_active = False
            return
        target = self.full_path[:, self.path_idx]
        dist_error = np.sqrt((target[0] - self.curr_x)**2 + (target[1] - self.curr_y)**2)
        ang_error = abs(np.arctan2(np.sin(target[2] - self.curr_theta), np.cos(target[2] - self.curr_theta)))
        if dist_error < 0.10 and ang_error < 0.10:
            self.path_idx += 1
            return
        ref = np.tile(target.reshape(3, 1), (1, self.N + 1))
        self.opti.set_value(self.p_start, [self.curr_x, self.curr_y, self.curr_theta])
        self.opti.set_value(self.p_ref, ref)
        try:
            sol = self.opti.solve()
            u_opt = sol.value(self.u)[:, 0]
            w = self.compute_wheel_speeds(u_opt[0], u_opt[1], u_opt[2])
            self.publish_wheels(*w)
            self.publish_predicted_horizon(sol.value(self.x))
        except: self.publish_wheels(0, 0, 0, 0)
    def compute_wheel_speeds(self, vx, vy, wz):
        L = self.Lx + self.Ly
        w = np.array([(vx - vy - L * wz) / self.Rw, (vx + vy + L * wz) / self.Rw,
                      (vx + vy - L * wz) / self.Rw, (vx - vy + L * wz) / self.Rw])
        max_w = np.max(np.abs(w))
        if max_w > self.max_wheel_speed: w = (w / max_w) * self.max_wheel_speed
        return w
    def publish_static_path(self):
        if self.full_path.shape[1] == 0: return
        ma = MarkerArray()
        m = Marker()
        m.header.frame_id, m.header.stamp = "map", self.get_clock().now().to_msg()
        m.ns, m.id, m.type, m.action = "original_path", 0, Marker.LINE_STRIP, Marker.ADD
        m.scale.x, m.color.r, m.color.g, m.color.a = 0.05, 1.0, 1.0, 1.0
        m.points = [Point(x=p[0], y=p[1], z=0.0) for p in self.full_path.T]
        ma.markers.append(m)
        self.marker_pub.publish(ma)
    def publish_predicted_horizon(self, x_plan):
        ma = MarkerArray()
        for i in range(0, x_plan.shape[1], 2):
            m = Marker()
            m.header.frame_id, m.header.stamp = "map", self.get_clock().now().to_msg()
            m.ns, m.id, m.type = "predicted_poses", i, Marker.ARROW
            m.pose.position.x, m.pose.position.y = x_plan[0, i], x_plan[1, i]
            m.pose.orientation.z, m.pose.orientation.w = np.sin(x_plan[2, i] / 2.0), np.cos(x_plan[2, i] / 2.0)
            m.scale.x, m.scale.y, m.scale.z = 0.2, 0.05, 0.05
            m.color.b, m.color.a = 1.0, 1.0
            ma.markers.append(m)
        self.marker_pub.publish(ma)
    def publish_wheels(self, w1, w2, w3, w4):
        msg = BaseWheelVel()
        msg.w1, msg.w2, msg.w3, msg.w4 = map(float, [w1, w2, w3, w4])
        self.wheel_pub.publish(msg)
def main():
    rclpy.init()
    node = WheelMPCNode()
    spin_thread = threading.Thread(target=rclpy.spin, args=(node,), daemon=True)
    spin_thread.start()
    if not node.get_map_to_odom_transform():
        return
    print("\n[MPC STATUS] Waiting for global Odometry...")
    while not node.odom_received and rclpy.ok():
        time.sleep(0.1)
    node.run_single_optimization()
    print(f"\n[MPC READY] Map Frame Position: x={node.curr_x:.2f}, y={node.curr_y:.2f}")
    input("\n>>> Press [ENTER] to follow path...")
    node.is_active = True
    try:
        while rclpy.ok(): time.sleep(0.5)
    except KeyboardInterrupt: pass
    finally:
        node.destroy_node()
        rclpy.shutdown()
if __name__ == '__main__':
    main()