#include "mecaBox.h"
#include <iostream>
#include <unistd.h>


int main(int argc, char** argv) {
    std::cout << "--- ESD PCI CAN Driver Test ---" << std::endl;

    // Initialize the mecaBox instance
    mecaBox robot;

    // 1. Open the CAN port (SocketCAN can0)
    if (robot.canopen() != 0) {
        std::cerr << "FAILED: Could not open can0. Is the interface up?" << std::endl;
        std::cerr << "Try: sudo ip link set can0 up type can bitrate 500000" << std::endl;
        return -1;
    }
    std::cout << "SUCCESS: CAN port opened." << std::endl;

    robot.startCANReceiver();
    // 2. Run the initialization sequence (NMT + SDO State Machine)
    if (robot.initialize() != 0) {
        std::cerr << "FAILED: Initialization sequence failed." << std::endl;
        return -1;
    }
    std::cout << "SUCCESS: Motors should now be in OPERATIONAL state (Solid LED)." << std::endl;

    // 3. Test a very slow rotation for 2 seconds
    std::cout << "Testing wheel movement (10 RPM)..." << std::endl;
    robot.wheel_velocity_command(10.0, 10.0, 10.0, 10.0);
    
    sleep(2);

    // 4. Stop and close
    std::cout << "Stopping motors..." << std::endl;
    robot.wheel_velocity_command(0, 0, 0, 0);
    robot.stop();

    return 0;
}