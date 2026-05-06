#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from base_com.msg import BaseWheelVel
import sys
import tty
import termios
import threading
import select

# Configuration
PUBLISH_RATE = 0.05  # 20Hz
KEY_TIMEOUT = 0.1    # 100ms before declaring "stop"

stop_event = threading.Event()
keys_lock = threading.Lock()
current_keys = set()

def read_keys():
    global current_keys
    fd = sys.stdin.fileno()
    old_settings = termios.tcgetattr(fd)
    try:
        tty.setraw(fd)
        while not stop_event.is_set():
            ready = select.select([sys.stdin], [], [], KEY_TIMEOUT)[0]

            with keys_lock:
                if ready:
                    ch = sys.stdin.read(1)
                    if ch in ('\x1b', '\x03'):  # Esc or Ctrl+C
                        stop_event.set()
                        break
                    # Accept both lowercase and uppercase
                    if ch in 'wsadqeWSADQE':
                        current_keys = {ch}
                else:
                    current_keys = set()
    finally:
        termios.tcsetattr(fd, termios.TCSADRAIN, old_settings)

class KeyboardPublisher(Node):
    def __init__(self):
        super().__init__('keyboard_publisher')
        self.pub = self.create_publisher(BaseWheelVel, 'robot_wheel_command', 10)

        self.kb_thread = threading.Thread(target=read_keys, daemon=True)
        self.kb_thread.start()

        self.create_timer(PUBLISH_RATE, self.timer_callback)

        sys.stdout.write("\r\n--- MobileArm Keyboard Controller ---\r\n")
        sys.stdout.write("W/S: Linear | A/D: Strafe | Q/E: Rotate\r\n")
        sys.stdout.write("Capslock ON = Fast | Capslock OFF = Slow\r\n")
        sys.stdout.write("Press ESC to exit safely.\r\n\n")
        sys.stdout.flush()

    def timer_callback(self):
        with keys_lock:
            keys = current_keys.copy()

        msg = BaseWheelVel()
        msg.w1 = msg.w2 = msg.w3 = msg.w4 = 0.0

        if keys:
            key = next(iter(keys))

            # Speed selection based on case
            if key.isupper():
                wl = 20.0
                wr = 20.0
            else:
                wl = 5.0
                wr = 5.0

            k = key.lower()

            if k == 'w': msg.w1 = msg.w2 = msg.w3 = msg.w4 = wl
            elif k == 's': msg.w1 = msg.w2 = msg.w3 = msg.w4 = -wl
            elif k == 'a': msg.w1, msg.w2, msg.w3, msg.w4 = -wl, wl, wl, -wl
            elif k == 'd': msg.w1, msg.w2, msg.w3, msg.w4 = wl, -wl, -wl, wl
            elif k == 'q': msg.w1, msg.w2, msg.w3, msg.w4 = -wr, wr, -wr, wr
            elif k == 'e': msg.w1, msg.w2, msg.w3, msg.w4 = wr, -wr, wr, -wr

        self.pub.publish(msg)

        status = f"STATUS: [w1:{msg.w1:>5.1f} | w2:{msg.w2:>5.1f} | w3:{msg.w3:>5.1f} | w4:{msg.w4:>5.1f}] RPM"
        sys.stdout.write(f"\r\033[K{status}")
        sys.stdout.flush()

def main(args=None):
    rclpy.init(args=args)
    node = KeyboardPublisher()
    try:
        while rclpy.ok() and not stop_event.is_set():
            rclpy.spin_once(node, timeout_sec=0.1)
    except KeyboardInterrupt:
        pass
    finally:
        stop_msg = BaseWheelVel()
        stop_msg.w1 = stop_msg.w2 = stop_msg.w3 = stop_msg.w4 = 0.0
        node.pub.publish(stop_msg)
        
        sys.stdout.write("\r\n\n[SHUTDOWN] Commands zeroed. Terminal restored.\r\n")
        sys.stdout.flush()
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()