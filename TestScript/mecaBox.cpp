/* mecaBox version 1.2025.08     */
/* By M.Sc. Xiang Chen          */
/* Insitute of Control Systems  */
/* University of Kaiserslautern-Landau */
/* chen@eit.uni-kl.de         */

#include <unistd.h>
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>     
#include <atomic>     
#include "SocketNTCAN.h"
#include "mecaBox.h"
#include <iomanip>
//#include "rclcpp/rclcpp.hpp"

#ifndef NTCAN_ID
#define NTCAN_ID(id) ((id) & 0x7FF)
#endif

#ifndef NTCAN_LEN_TO_DATASIZE
#define NTCAN_LEN_TO_DATASIZE(len) ((len) & 0x0F)
#endif


// Constructor
mecaBox::mecaBox() : canmaster(std::make_unique<SocketNTCAN>()) {
    // Constructor implementation
    // The unique_ptr is initialized in the member initializer list
}

// Destructor
mecaBox::~mecaBox() {
    // Stop PDO receiver before closing CAN    
    stopCANReceiver();  
    // Destructor implementation
    if (canmaster) {
        canmaster->close(); // Ensure CAN connection is properly closed
    }
    // unique_ptr automatically handles memory cleanup
}

// opens the CAN port.
int mecaBox::canopen(void){
    if (canmaster->open() != 0) {
        std::cerr << "[mecaBox] ERROR: Failed to open CAN bus" << std::endl;
        return -1;
    }
    return 0;
}

// 
// Setup motor drive and CANopen communication
// 1. NMT state to "operation enable"
// 2. Mode: Profile velcotiy mode
// 3. Filter: CAN message filter
// 4. Enable PDO sending velocity acutal value
int mecaBox::initialize(void){
    // initialize CAN connection and set wheels to Profile Velocity Mode

    if (!canmaster) {
        std::cerr << "[mecaBox] ERROR: CAN master not initialized" << std::endl;
        return -1;
    }
    

    if (setupFilters() != 0) {
        std::cerr << "[mecaBox] WARNING: Failed to load CAN filter. Please check the error message." << std::endl;
    }

    std::cout << "[mecaBox] CAN bus initialized." << std::endl;
    usleep(ONE_SEC);
    
    // start remote nodes (NMT message)
    std::cout << "[mecaBox] NMT: start remote nodes." << std::endl;

    canmaster->cmsg_tx[0].id = 0x000; // NMT broadcast
    canmaster->cmsg_tx[0].len = 0x02;
    canmaster->cmsg_tx[0].len |= canmaster->cmsg_tx[0].len + (canmaster->rtr<<4);
    canmaster->cmsg_tx[0].data[0] = NMT_START_REMOTE_NODES; // command to start remote node
    canmaster->cmsg_tx[0].data[1] = 0x00; // node ID: 0x00 = broadcast
    canmaster->transmit();
    usleep(100*ONE_MS);

    // CANopen State Machine Sequence
    // From shutdown to "ready to switch on" 
    std::cout << "[mecaBox] SDO: State -> Ready to Switch On" << std::endl;
    for (uint16_t nodeId = 1; nodeId <= 4; nodeId++) {
        sendSDOCommand(nodeId, 0x2B, 0x6040, 0x00, CONTROLWORD_READY_TO_SWITCH_ON);
        usleep(2000); // Give 2ms between nodes to prevent Bus-Off
    }
    usleep(100*ONE_MS);
      
    // switch on - using sendSDOCommand  
    std::cout << "[mecaBox] SDO: State -> Switched On" << std::endl; 
    for (uint16_t nodeId = 1; nodeId <= 4; nodeId++) {
        sendSDOCommand(nodeId, 0x2B, 0x6040, 0x00, CONTROLWORD_SWITCH_ON);
    }
    usleep(100*ONE_MS);

    // enable operation
    std::cout << "[mecaBox] SDO: State -> Operation Enabled" << std::endl;
    for (uint16_t nodeId = 1; nodeId <= 4; nodeId++) {
        sendSDOCommand(nodeId, 0x2B, 0x6040, 0x00, CONTROLWORD_ENABLE_OPERATION);
    }
    usleep(100*ONE_MS);

    // set profile velocity mode
    std::cout << "[mecaBox] SDO: Mode -> Profile Velocity" << std::endl;
    for (uint16_t nodeId = 1; nodeId <= 4; nodeId++) {
        sendSDOCommand(nodeId, 0x2F, 0x6060, 0x00, OPERATION_MODE_PROFILE_VELOCITY);
    }
    usleep(100*ONE_MS);
    std::cout << "[mecaBox] SDO: Profile velocity mode activated. Ready for operation." << std::endl;

    // Simple PDO enablement
    // 
    startSYNCMaster();
    if (configurePDOforSLAM()!=0){
        std::cout << "[WARNING] [mecaBox] [initialize] TPDO3 transmission setting failed." << std::endl;
    }else{
        std::cout << "[LOG] [mecaBox] [initialize] TPDO3 transmission setting succeeded." << std::endl;
    }
    
    std::cout << "[mecaBOX] Initialization completed." << std::endl;
    return 0;
} // eof ininialize


// stop motor control and CAN interface
int mecaBox::stop(void){
    std::cout << "[mecaBox] Stopping control..." << std::endl;
    stopSYNCMaster();
    // Step 1: disable voltage for all nodes - using sendSDOCommand
    std::cout << "[mecaBox] SDO: Disabling voltage for all nodes" << std::endl;
    for (uint16_t nodeId = 1; nodeId <= 4; nodeId++) {
        sendSDOCommand(nodeId, 0x2B, 0x6040, 0x00, CONTROLWORD_DISABLE_VOLTAGE);
    }
    std::cout << "[mecaBox] Voltage disabled." << std::endl;
    usleep(100*ONE_MS);
    
    // Step 2: Stop all remote nodes via NMT
    std::cout << "[mecaBox] NMT: Stopping remote nodes" << std::endl;
    sendNMTCommand(0x02, 0x00); // Stop all remote nodes
    usleep(100*ONE_MS);
    
    // Step 3: Close CAN port
    canmaster->close();
    std::cout << "[mecaBox] CAN Port closed." << std::endl;
    return 0;
} 

// send wheel velocity values
int mecaBox::wheel_velocity_command(double w1, double w2, double w3, double w4)
{
    /* robot wheel velocity control, the inputs in rpm */
    /* w1: front left wheel;     w2: front right wheel;    */
    /* w3: back left wheel;      w4: back right wheel;     */
    // unit of input: rpm of wheel side
    // also note that velocity of w1 and w3 should be inverted, because the positive rotation direction is clockwise.

    // Validate inputs
    if (std::abs(w1) > WHEEL_VELOCITY_CMD_LIMIT || std::abs(w2) > WHEEL_VELOCITY_CMD_LIMIT ||
        std::abs(w3) > WHEEL_VELOCITY_CMD_LIMIT || std::abs(w4) > WHEEL_VELOCITY_CMD_LIMIT) {
        std::cerr << "[mecaBox] ERROR: Wheel velocity exceeds limits" << std::endl;
        return -1;
    }
    
    // Convert wheel velocities to integer values
    int32_t velocities[4] = {
        static_cast<int32_t>(-w1 * VELOCITY_FACTOR),  // w1: front left (inverted)
        static_cast<int32_t>(w2 * VELOCITY_FACTOR),   // w2: front right
        static_cast<int32_t>(-w3 * VELOCITY_FACTOR),  // w3: back left (inverted)
        static_cast<int32_t>(w4 * VELOCITY_FACTOR)    // w4: back right
    };

    
    // set target velocity for each node - using sendSDOCommand
    for (uint16_t nodeId = 1; nodeId <= 4; nodeId++) {
        sendSDOCommand(nodeId, 0x23, 0x60FF, 0x00, static_cast<uint32_t>(velocities[nodeId-1]));
        //usleep(1000); //CAREFUL HERE!!
    }
    return 0;
}

// general SDO message for drive configuration
void mecaBox::sendSDOCommand(uint16_t nodeId, uint8_t cmd, 
                           uint16_t index, uint8_t subIndex, 
                           uint32_t data) 
{
    canmaster->cmsg_tx[0].id = 0x600 + nodeId;
    canmaster->cmsg_tx[0].len = 0x08;
    canmaster->cmsg_tx[0].len |= canmaster->cmsg_tx[0].len + (canmaster->rtr<<4);
    canmaster->cmsg_tx[0].data[0] = cmd;
    canmaster->cmsg_tx[0].data[1] = index & 0xFF;
    canmaster->cmsg_tx[0].data[2] = (index >> 8) & 0xFF;
    canmaster->cmsg_tx[0].data[3] = subIndex;
    canmaster->cmsg_tx[0].data[4] = data & 0xFF;
    canmaster->cmsg_tx[0].data[5] = (data >> 8) & 0xFF;
    canmaster->cmsg_tx[0].data[6] = (data >> 16) & 0xFF;
    canmaster->cmsg_tx[0].data[7] = (data >> 24) & 0xFF;
    canmaster->transmit();
}

// general NMT command for state machine 
void mecaBox::sendNMTCommand(uint8_t cmd, uint8_t nodeId) {
    canmaster->cmsg_tx[0].id = 0x000;
    canmaster->cmsg_tx[0].len = 0x02;
    canmaster->cmsg_tx[0].len |= canmaster->cmsg_tx[0].len + (canmaster->rtr<<4);
    canmaster->cmsg_tx[0].data[0] = cmd;
    canmaster->cmsg_tx[0].data[1] = nodeId;
    canmaster->transmit();
}

// reset canopen devices
int mecaBox::reset(void) {
    std::cout << "[mecaBox] Resetting all CANopen nodes..." << std::endl;
    
    if (!canmaster) {
        std::cerr << "[mecaBox] ERROR: CAN master not initialized for reset" << std::endl;
        return -1;
    }
    
    // Open CAN if not already open
    if (canmaster->open() != 0) {
        std::cerr << "[mecaBox] ERROR: Failed to open CAN bus for reset" << std::endl;
        return -1;
    }

    // Step 1: Stop all remote nodes via NMT
    std::cout << "[mecaBox] NMT: Stopping all remote nodes" << std::endl;
    sendNMTCommand(0x02, 0x00); // Stop all remote nodes (broadcast)
    usleep(100*ONE_MS);
    
    // Step 2: Reset all nodes to pre-operational state
    std::cout << "[mecaBox] NMT: Resetting nodes to pre-operational" << std::endl;
    sendNMTCommand(0x80, 0x00); // Reset node (broadcast)
    usleep(500*ONE_MS); // Wait longer for reset to complete
    
    // Step 3: Reset communication for each node individually (more reliable)
    std::cout << "[mecaBox] NMT: Individual node communication reset" << std::endl;
    for (uint8_t nodeId = 1; nodeId <= 4; nodeId++) {
        sendNMTCommand(0x82, nodeId); // Reset communication
        usleep(50*ONE_MS);
    }
    
    // Step 4: Send emergency stop via SDO to disable any active operations
    std::cout << "[mecaBox] SDO: Emergency stop for all nodes" << std::endl;
    for (uint16_t nodeId = 1; nodeId <= 4; nodeId++) {
        // Try to send disable voltage command (may fail if node not ready, but that's OK)
        sendSDOCommand(nodeId, 0x2B, 0x6040, 0x00, CONTROLWORD_DISABLE_VOLTAGE);
        usleep(10*ONE_MS);
    }
    
    // Step 5: Put nodes back to pre-operational state
    std::cout << "[mecaBox] NMT: Setting nodes to pre-operational" << std::endl;
    sendNMTCommand(0x80, 0x00); // Pre-operational (broadcast)
    usleep(200*ONE_MS);
    
    std::cout << "[mecaBox] Reset completed. Nodes should be in clean state." << std::endl;
    return 0;
}


// Add node to the CAN receiver filter
// only the message with the canID will be received and processed.
int mecaBox::addCANFilter(uint32_t canID) {
    // Assuming you have a SocketNTCAN member variable
    return canmaster->addCANFilter(canID);
}


// check CAN handle status
bool mecaBox::isCANHandleValid() {
    if (!canmaster) {
        std::cout << "CAN master not initialized" << std::endl;
        return false;
    }
    
    // You might need to add a public method to SocketNTCAN to check handle validity
    // For now, try a simple receive test
    CMSG test_msg;
    int result = canmaster->receive(test_msg);
    
    // If we get error 273, handle is invalid
    return (result != -273);  // Adjust based on how your receive() returns the error
}

// Start the thread of receiving CAN messages
int mecaBox::startCANReceiver() {
    if (receiver_running) {
        std::cout << "[mecaBox] CAN receiver already running" << std::endl;
        return 0;
    }
    
    if (!canmaster || !canmaster->isRxHandleValid()) {
        std::cerr << "[mecaBox] ERROR: CAN interface not ready for receiving" << std::endl;
        return -1;
    }
    
    receiver_running = true;
    can_receiver_thread = std::thread(&mecaBox::canReceiverLoop, this);
    
    std::cout << "[mecaBox] CAN receiver thread started" << std::endl;
    return 0;
}

// The thread function of receiving CAN messages
void mecaBox::canReceiverLoop() {
    std::cout << "[mecaBox] CAN receiver thread running..." << std::endl;
    
    CMSG received_msg;
    int consecutive_errors = 0;
    const int MAX_ERRORS = 10;
    
    while (receiver_running) {
        // Try to receive a message (non-blocking)
        int result = canmaster->receive(received_msg);

        if (result > 0) {
            // Message received successfully
            consecutive_errors = 0;  // Reset error counter
            
            // Store the message (thread-safe)
            {
                std::lock_guard<std::mutex> lock(received_data_mutex);
                latest_messages.push_back(received_msg);
                
                // Keep only last 100 messages to prevent memory growth
                if (latest_messages.size() > 100) {
                    latest_messages.erase(latest_messages.begin());
                }
                
                total_messages_received++;
            }
            
            // ---------------------------
            // OPTION 1. PRINT ALL MESSAGES 
            // int len = NTCAN_LEN_TO_DATASIZE(received_msg.len);
            // std::cout << "[CAN-RX] ID: 0x" << std::hex << NTCAN_ID(received_msg.id) 
            //           << std::dec << ", Len: " << len << ", Data: ";
            // for (int i = 0; i < len; i++) {
            //     printf("%02x ", received_msg.data[i]);
            // }
            // std::cout << std::endl;
            // ---------------------------

            // OPTION 2.  ONLY PRINT PDO MESSAGES (0x381-0x384)
            uint32_t canId = NTCAN_ID(received_msg.id);
            if (canId >= 0x381 && canId <= 0x384) {
                // ---------------------------
                // this snippet is used for first step debugging, it shows the whole message.
                // int len = NTCAN_LEN_TO_DATASIZE(received_msg.len);
                // std::cout << "[PDO-RX] ID: 0x" << std::hex << canId 
                //           << std::dec << ", Len: " << len << ", Data: ";
                // for (int i = 0; i < len; i++) {
                //     printf("%02x ", received_msg.data[i]);
                // }
                // std::cout << std::endl;
                // end of the test snippet
                // ---------------------------

                // 1. parse the message
                // decodePDOMessage(received_msg);
                // 2. save the respond to the private variables for ROS application.
                updateWheelData(received_msg);
            }

        }
        else if (result == -1) {
            // No message available (timeout) - this is normal
            consecutive_errors = 0;
        }
        else {
            // Error occurred
            consecutive_errors++;
            if (consecutive_errors >= MAX_ERRORS) {
                std::cerr << "[mecaBox] Too many consecutive CAN receive errors, stopping receiver" << std::endl;
                break;
            }
        }
        // Small delay to prevent busy waiting
        usleep(100); // 0.1ms
    }
    
    std::cout << "[mecaBox] CAN receiver thread stopped" << std::endl;
}


// stop the receiver thread
void mecaBox::stopCANReceiver() {
    receiver_running = false;
    
    if (can_receiver_thread.joinable()) {
        can_receiver_thread.join();
    }
    
    std::cout << "[mecaBox] CAN receiver thread stopped" << std::endl;
}

// setup the default filters for the robot motion control and encoder feedback
int mecaBox::setupFilters() {
    // Setup the CAN receiver filters (only the added message ID will be considered)
    
    // Add filter for test message (like receiver.cpp)
    if (canmaster->addCANFilter(0x123) != 0) {
        std::cerr << "[mecaBox] ERROR: Failed to add CAN filter for 0x123" << std::endl;
        return -1;
    }
    std::cout << "[mecaBox] Added CAN filter for ID 0x123" << std::endl;
    
    // Add filters for motor PDO messages (if you want to test those too)
    for (uint32_t id = 0x381; id <= 0x384; id++) {
        if (canmaster->addCANFilter(id) != 0) {
            std::cerr << "[mecaBox] ERROR: Failed to add CAN filter for 0x" 
                      << std::hex << id << std::endl;
            return -1;
        }
        std::cout << "[mecaBox] Added CAN filter for ID 0x" << std::hex << id << std::dec << std::endl;
    }
    
    // Add filters for motor PDO messages (if you want to test those too)
    for (uint32_t id = 0x581; id <= 0x584; id++) {
        if (canmaster->addCANFilter(id) != 0) {
            std::cerr << "[mecaBox] ERROR: Failed to add CAN filter for 0x" 
                      << std::hex << id << std::endl;
            return -1;
        }
        std::cout << "[mecaBox] Added CAN filter for ID 0x" << std::hex << id << std::dec << std::endl;
    }

    std::cout << "[mecaBox] Basic CAN test setup completed" << std::endl;
    return 0;
}

// Enable TxPDO3 of each device to send data
int mecaBox::configurePDOforSLAM() {
    std::cout << "[mecaBox] Configuring TPDO3 for SLAM (Synchronous Cyclic)" << std::endl;   

    for (uint16_t nodeId = 1; nodeId <= 4; nodeId++) {
        std::cout << "[mecaBox] Configuring TPDO3 for Node " << nodeId << std::endl;
        
        // Disable TPDO3 first
        uint32_t invalidCobId = (0x380 + nodeId) | 0x80000000;
        sendSDOCommand(nodeId, 0x23, 0x1802, 0x01, invalidCobId);
        usleep(10*ONE_MS);
        
        // Set synchronous cyclic transmission (every 5th SYNC message)
        sendSDOCommand(nodeId, 0x2F, 0x1802, 0x02, 5);  // Every 5th SYNC = regular transmission
        usleep(5*ONE_MS);
        
        // Re-enable TPDO3
        uint32_t validCobId = 0x380 + nodeId;
        sendSDOCommand(nodeId, 0x23, 0x1802, 0x01, validCobId);
        usleep(10*ONE_MS);
        
        std::cout << "[mecaBox] TPDO3 configured for Node " << nodeId 
                  << " (Synchronous cyclic, every 5th SYNC)" << std::endl;
    }
    
    return 0;
}

// Start thread for send SYNC signal to the CAN devices to trigger feedback of sensor data
void mecaBox::startSYNCMaster() {
    sync_running = true;
    sync_thread = std::thread(&mecaBox::syncMasterLoop, this);
    std::cout << "[mecaBox] SYNC master started" << std::endl;
}

// The loop for sending SYNC signal to get the PDO motor feedback.
void mecaBox::syncMasterLoop() {

    // Validate frequency range
    if (pdo_frequency < 1 || pdo_frequency > 200) {
        std::cerr << "[ERROR] [mecaBox]][syncMasterLoop] Invalid PDO frequency: " << pdo_frequency 
                  << " Hz. Must be between 1-200 Hz" << std::endl;
        std::cerr << "Using default value: 50Hz" <<std::endl;
        pdo_frequency = 50; 
    }

    int factor = 1000/pdo_frequency/5;

    while (sync_running) {
        // Send SYNC message
        canmaster->cmsg_tx[0].id = 0x080;  // SYNC COB-ID
        canmaster->cmsg_tx[0].len = 0x00;  // SYNC has no data
        canmaster->transmit();

        // --------------------
        // Examples of PDO frequency calculation
        //
        // usleep(4*ONE_MS);  // Send SYNC every 4ms (250Hz)
        // With transmission type 5, PDO will be sent every 5th SYNC = 50Hz
        // 
        // usleep(10*ONE_MS);  // Send SYNC every 10ms (100Hz)
        // With transmission type 5, PDO will be sent every 5th SYNC = 20Hz
        // --------------------
        usleep(factor*ONE_MS);  // Send SYNC every <factor>-ms. 
    }
}

// stop the thread
void mecaBox::stopSYNCMaster() {
    sync_running = false;
    if (sync_thread.joinable()) {
        sync_thread.join();
    }
}

// Parse the received PDO (general purpose)
void mecaBox::decodePDOMessage(const CMSG& msg) {
    uint32_t canId = NTCAN_ID(msg.id);
    if (canId < 0x381 || canId > 0x384) return;
    
    int len = NTCAN_LEN_TO_DATASIZE(msg.len);
    uint8_t nodeId = canId - 0x380;
    
    // Get current timestamp
    auto current_time = std::chrono::high_resolution_clock::now();
    
    // Calculate time difference from last message of this node
    double time_diff_ms = 0.0;
    if (last_message_time[nodeId - 1].time_since_epoch().count() != 0) {
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
            current_time - last_message_time[nodeId - 1]);
        time_diff_ms = duration.count() / 1000.0;  // Convert to milliseconds
    }
    
    // Update last message time for this node
    last_message_time[nodeId - 1] = current_time;
    
    // Update message statistics
    message_count[nodeId - 1]++;
    if (time_diff_ms > 0) {
        total_time_diff[nodeId - 1] += time_diff_ms;
        
        // Track min/max timing
        if (min_time_diff[nodeId - 1] == 0 || time_diff_ms < min_time_diff[nodeId - 1]) {
            min_time_diff[nodeId - 1] = time_diff_ms;
        }
        if (time_diff_ms > max_time_diff[nodeId - 1]) {
            max_time_diff[nodeId - 1] = time_diff_ms;
        }
    }
    
    std::cout << "[PDO-DECODE] Wheel " << (int)nodeId;
    
    // Display timing information
    if (time_diff_ms > 0) {
        double avg_time = total_time_diff[nodeId - 1] / (message_count[nodeId - 1] - 1);
        double frequency = 1000.0 / time_diff_ms;  // Hz
        
        std::cout << " (Δt: " << std::fixed << std::setprecision(1) << time_diff_ms 
                  << "ms, " << std::setprecision(1) << frequency << "Hz"
                  << ", avg: " << std::setprecision(1) << avg_time << "ms): ";
    } else {
        std::cout << " (first msg): ";
    }
    
    if (len >= 6) {
        // Extract StatusWord (first 2 bytes) - DRIVE STATUS
        uint16_t statusWord = msg.data[0] | (msg.data[1] << 8);
        
        // Extract Velocity Actual Value (next 4 bytes)
        int32_t velocity_raw = msg.data[2] | (msg.data[3] << 8) | 
                              (msg.data[4] << 16) | (msg.data[5] << 24);
        
        // Convert to RPM
        double velocity_rpm = velocity_raw / VELOCITY_FACTOR;
        
        // Apply wheel-specific inversion (same as in wheel_velocity_command)
        if (nodeId == 1 || nodeId == 3) {  // Front left (w1) and back left (w3)
            velocity_rpm = -velocity_rpm;   // Apply same inversion as command
        }
        
        // Convert to rad/s
        double velocity_rad_s = velocity_rpm * (2.0 * M_PI / 60.0);
        
        // Simplified status display (you can expand this as needed)
        std::cout << "Status: 0x" << std::hex << statusWord << std::dec;
        // Key status indicators
        if (statusWord & 0x0004) std::cout << " [OP]";
        else std::cout << " [DISABLED]";
        if (statusWord & 0x0008) std::cout << " [FAULT]";
        if (statusWord & 0x0400) std::cout << " [TGT]";
        // Display velocity
        std::cout << " | Vel: " << std::fixed << std::setprecision(1) 
                  << velocity_rpm << "rpm (" << std::setprecision(3) 
                  << velocity_rad_s << "rad/s)";
        std::cout << std::endl;
    } else {
        std::cout << "Invalid PDO length: " << len << std::endl;
    }
}

// Parse the received PDO into meaningful encoder readings (SI values) and put them into local variables for ROS interface
void mecaBox::updateWheelData(const CMSG& msg) {
    // check if the message comes from the four drives (COB-ID 0x381-0x384)
    uint32_t canId = NTCAN_ID(msg.id);
    uint8_t node_id = canId - 0x380;    
    if (node_id < 1 || node_id > 4) return;
    
    std::lock_guard<std::mutex> lock(wheel_data_mutex);
    auto& wheel = wheel_data[node_id - 1];
    
    // Update timing
    auto current_time = std::chrono::high_resolution_clock::now();
    if (wheel.message_count > 0) {
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
            current_time - wheel.last_update);
        double time_diff_ms = duration.count() / 1000.0;
        wheel.frequency_hz = 1000.0 / time_diff_ms;
    }
    
    wheel.last_update = current_time;
    wheel.message_count++;
    
    // Decode PDO data
    if (NTCAN_LEN_TO_DATASIZE(msg.len) >= 6) {
        wheel.status_word = msg.data[0] | (msg.data[1] << 8);
        
        int32_t velocity_raw = msg.data[2] | (msg.data[3] << 8) | 
                              (msg.data[4] << 16) | (msg.data[5] << 24);
        
        wheel.velocity_rpm = velocity_raw / VELOCITY_FACTOR;
        if (node_id == 1 || node_id == 3) {
            wheel.velocity_rpm = -wheel.velocity_rpm;
        }
        
        wheel.velocity_rad_s = wheel.velocity_rpm * (2.0 * M_PI / 60.0);
        
        // Decode status
        wheel.operational = (wheel.status_word & 0x0004) != 0;
        wheel.fault = (wheel.status_word & 0x0008) != 0;
        wheel.target_reached = (wheel.status_word & 0x0400) != 0;
        
        // Integrate position (simple Euler integration)
        static auto last_integration_time = current_time;
        auto dt = std::chrono::duration_cast<std::chrono::microseconds>(
            current_time - last_integration_time).count() / 1000000.0;
        wheel.position_rad += wheel.velocity_rad_s * dt;
        last_integration_time = current_time;

        // debug printing
        // Simplified status display (you can expand this as needed)
        // std::cout << "Status: 0x" << std::hex << wheel.status_word  << std::dec;
        // // Key status indicators
        // if (wheel.status_word  & 0x0004) std::cout << " [OP]";
        //     else std::cout << " [DISABLED]";
        // if (wheel.status_word & 0x0008) std::cout << " [FAULT]";
        // if (wheel.status_word & 0x0400) std::cout << " [TGT]";
        // // Display velocity
        // std::cout << " | Vel: " << std::fixed << std::setprecision(1) 
        //           << wheel.velocity_rpm  << "rpm (" << std::setprecision(3) 
        //           << wheel.velocity_rad_s << "rad/s)";
        // std::cout << std::endl;
    }
}

// check if the CAN connections to the drives are still okay
bool mecaBox::allWheelsHealthy() const {
    std::lock_guard<std::mutex> lock(wheel_data_mutex);
    
    for (int i = 0; i < 4; i++) {
        const auto& wheel = wheel_data[i];
        
        // Check if wheel data is valid and recent
        if (!wheel.isValid()) {
            return false;
        }
        
        // Check if data is fresh (within last 0.5 seconds)
        if (wheel.getDataAge() > 0.5) {
            return false;
        }
        
        // Check for faults
        if (wheel.fault) {
            return false;
        }
        
        // Check if wheel is operational
        if (!wheel.operational) {
            return false;
        }
    }
    
    return true;
}


