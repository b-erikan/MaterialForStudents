import rclpy
from rclpy.node import Node
from rclpy.qos import QoSProfile, ReliabilityPolicy, HistoryPolicy, DurabilityPolicy
from nav_msgs.msg import Odometry
import matplotlib.pyplot as plt
import math
import os
import csv

class OdomPlotter(Node):
    def __init__(self):
        super().__init__('odom_plotter')
        
        # Matching your 'ros2 topic info' output exactly
        qos_profile = QoSProfile(
            reliability=ReliabilityPolicy.RELIABLE,
            durability=DurabilityPolicy.VOLATILE,
            history=HistoryPolicy.KEEP_LAST,
            depth=10
        )

        self.subscription = self.create_subscription(
            Odometry,
            '/odometry/filtered',
            self.odom_callback,
            qos_profile)
        
        self.data = {
            'x': [], 'y': [], 'theta': [],
            'vx': [], 'vy': [], 'omega': []
        }
        self.msg_count = 0
        print('[INFO] Subscriber started. Waiting for messages on /odometry/filtered...')

    def euler_from_quaternion(self, q):
        # Yaw calculation (rotation around Z)
        siny_cosp = 2 * (q.w * q.z + q.x * q.y)
        cosy_cosp = 1 - 2 * (q.y * q.y + q.z * q.z)
        return math.atan2(siny_cosp, cosy_cosp)

    def odom_callback(self, msg):
        # Extract data
        self.data['x'].append(msg.pose.pose.position.x)
        self.data['y'].append(msg.pose.pose.position.y)
        self.data['theta'].append(self.euler_from_quaternion(msg.pose.pose.orientation))
        
        self.data['vx'].append(msg.twist.twist.linear.x)
        self.data['vy'].append(msg.twist.twist.linear.y)
        self.data['omega'].append(msg.twist.twist.angular.z)
        
        self.msg_count += 1
        if self.msg_count % 10 == 0:
            print(f'[DEBUG] Received {self.msg_count} messages...', end='\r')

    def plot_data(self):
        if not self.data['x']:
            print("\n[WARN] No data was collected. Check if the publisher is sending data while the node is running.")
            return

        print(f"\n[INFO] Plotting {len(self.data['x'])} data points...")

        fig, axs = plt.subplots(2, 3, figsize=(14, 8))
        fig.suptitle('Robot Odometry: Filtered State', fontsize=16)

        # Top Row: Positions
        axs[0, 0].plot(self.data['x'], color='tab:blue')
        axs[0, 0].set_title('X Position (m)')

        axs[0, 1].plot(self.data['y'], color='tab:green')
        axs[0, 1].set_title('Y Position (m)')

        axs[0, 2].plot(self.data['theta'], color='tab:red')
        axs[0, 2].set_title('Theta (rad)')

        # Bottom Row: Velocities
        axs[1, 0].plot(self.data['vx'], color='tab:cyan')
        axs[1, 0].set_title('X Velocity (m/s)')

        axs[1, 1].plot(self.data['vy'], color='tab:pink')
        axs[1, 1].set_title('Y Velocity (m/s)')

        axs[1, 2].plot(self.data['omega'], color='tab:orange')
        axs[1, 2].set_title('Omega (rad/s)')

        for ax in axs.flat:
            ax.grid(True, linestyle='--', alpha=0.7)
            ax.set_xlabel('Samples')

        plt.tight_layout(rect=[0, 0.03, 1, 0.95])

        # ---- SAVE FIGURE ----
        save_dir = os.path.expanduser(
            "~/Projects/Ahmet/Mobile_Motion_Controller/Controller_Logs"
        )
        os.makedirs(save_dir, exist_ok=True)

        save_path = os.path.join(save_dir, "odom_plot.png")
        plt.savefig(save_path, dpi=300)

        print(f"[INFO] Plot saved to: {save_path}")

        plt.show()
    def save_csv(self):
        save_dir = os.path.expanduser(
            "~/Projects/Ahmet/Mobile_Motion_Controller/Controller_Logs"
        )
        os.makedirs(save_dir, exist_ok=True)

        save_path = os.path.join(save_dir, "odom_log.csv")

        print(f"[INFO] Saving CSV to: {save_path}")

        with open(save_path, mode='w', newline='') as file:
            writer = csv.writer(file)

            # Header
            writer.writerow([
                "x", "y", "theta",
                "vx", "vy", "omega"
            ])

            # Row-wise write
            for i in range(len(self.data["x"])):
                writer.writerow([
                    self.data["x"][i],
                    self.data["y"][i],
                    self.data["theta"][i],
                    self.data["vx"][i],
                    self.data["vy"][i],
                    self.data["omega"][i],
                ])

        print("[INFO] CSV saved successfully.")

def main(args=None):
    rclpy.init(args=args)
    node = OdomPlotter()
    
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        # We don't log here to avoid the RCLError you saw
        pass
    finally:
        # Step 1: Safely shut down ROS
        if rclpy.ok():
            node.destroy_node()
            rclpy.shutdown()
        
        node.save_csv()
        node.plot_data()

if __name__ == '__main__':
    main()
