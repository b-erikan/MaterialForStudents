#ifndef MECABOX_H
#define MECABOX_H
#include <iostream>
#include <vector>
#include <thread>   // Required for std::thread
#include <atomic>   // Required for std::atomic
#include <mutex>
#include <memory>
#include <array>    // Required for std::array
#include <chrono>

// 1. You MUST include your Socket header so the compiler knows what SocketNTCAN is
#include "SocketNTCAN.h"


#include <iomanip>
#include <cmath>

// Timing Constants
#define ONE_MS 1000
#define ONE_SEC 1000000

// CANopen NMT Commands
#define NMT_START_REMOTE_NODES 0x01
#define NMT_STOP_REMOTE_NODES 0x02
#define NMT_ENTER_PRE_OPERATIONAL 0x80
#define NMT_RESET_NODE 0x81
#define NMT_RESET_COMMUNICATION 0x82

// CANopen Controlword (Object 6040h) Bits
#define CONTROLWORD_READY_TO_SWITCH_ON 0x0006
#define CONTROLWORD_SWITCH_ON 0x0007
#define CONTROLWORD_ENABLE_OPERATION 0x000F
#define CONTROLWORD_HALT 0x0100
#define CONTROLWORD_FAULT_RESET 0x0080
#define CONTROLWORD_DISABLE_VOLTAGE 0x0000

// Operation Modes (Object 6060h)
#define OPERATION_MODE_PROFILE_POSITION 1
#define OPERATION_MODE_PROFILE_VELOCITY 3
#define OPERATION_MODE_HOMING 6

// Hardware Specifics (Check these against your motor manual if behavior is odd)
#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif
#define VELOCITY_FACTOR 1.0  // Adjust this based on your motor's internal scaling
#define WHEEL_VELOCITY_CMD_LIMIT 500.0 // Safety limit in RPM

// Define WheelData BEFORE the mecaBox class
struct WheelData {
    uint16_t status_word;
    double velocity_rpm;
    double velocity_rad_s;
    double position_rad;
    bool operational;
    bool fault;
    bool target_reached;
    int message_count;
    double frequency_hz;
    std::chrono::high_resolution_clock::time_point last_update;

    WheelData() : status_word(0), velocity_rpm(0.0), velocity_rad_s(0.0), 
                  position_rad(0.0), operational(false), fault(false), 
                  target_reached(false), message_count(0), frequency_hz(0.0) {}

    bool isValid() const { return message_count > 0; }
    double getDataAge() const {
        auto now = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<double>(now - last_update).count();
    }
};
class mecaBox
{
private:
    // PDO data frequency

    // Wheel data
    std::array<WheelData, 4> wheel_data;
    mutable std::mutex wheel_data_mutex;

    std::unique_ptr<SocketNTCAN> canmaster;
    
    // general CAN receiver test 
    std::thread can_receiver_thread;
    std::atomic<bool> receiver_running{false};
    std::mutex received_data_mutex;
    // storage for received messages
    std::vector<CMSG> latest_messages;
    int total_messages_received = 0;

    // for PDO
    std::thread pdo_receiver_thread;
    std::atomic<bool> pdo_running{false};
    std::mutex data_mutex;
    std::vector<double> latest_velocities{4, 0.0};
    std::vector<uint16_t> latest_statuswords{4, 0x0000};
    bool data_updated{false};
    // PDO sync master
    std::thread sync_thread;
    std::atomic<bool> sync_running{false};
    
    // Timing analysis for PDO messages
    std::chrono::high_resolution_clock::time_point last_message_time[4];  // For 4 nodes
    uint32_t message_count[4] = {0, 0, 0, 0};                            // Message counters
    double total_time_diff[4] = {0.0, 0.0, 0.0, 0.0};                   // Sum of time differences
    double min_time_diff[4] = {0.0, 0.0, 0.0, 0.0};                     // Minimum time between messages
    double max_time_diff[4] = {0.0, 0.0, 0.0, 0.0};                     // Maximum time between messages

    int pdo_frequency = 50; 

public:
    // constructor and destructor
    mecaBox();
    ~mecaBox();

    int reset(void);

    // delete the copy constructor and copy assignment operator
    mecaBox(const mecaBox&) = delete;            // prevent creating new mecaBox instances y copying another one
    mecaBox& operator=(const mecaBox&) = delete; // prevent assigning one mecaBox to another
    
    int canopen(void);
    int initialize(void);
    int addCANFilter(uint32_t canID);   // append a can-id to the filter

    int stop(void);
    // int wheel_position_command(double q1, double q2, double q3, double q4);
    int wheel_velocity_command(double w1, double w2, double w3, double w4); // unit: rpm
    // int wheel_torque_command(double t1, double t2, double t3, double t4);
    // int wheel_position_read(std::vector<double> &position_rad);
    // int wheel_velocity_read(std::vector<double> &velocity_rad_sec);
    // int wheel_torque_read(std::vector<double> &torque_Nm);

    // basic PDO and NMT message functions
    void sendSDOCommand(uint16_t nodeId, uint8_t cmd, 
                   uint16_t index, uint8_t subIndex, 
                   uint32_t data);
    void sendNMTCommand(uint8_t cmd, uint8_t nodeId = 0x00);

    // PDO functions for getting encoder data
    int setupFilters(); // setup of the default can message filters for robot control
    int configurePDOforSLAM(); // enable PDO message feedback from the motor contorllers

    // basic can receiver methods
    int startCANReceiver();                    // Start receiver thread
    void stopCANReceiver();                    // Stop receiver thread
    void canReceiverLoop();                    // Thread function
    void decodePDOMessage(const CMSG& msg);
    // Access received data (debugging use)
    void configurePDOFrequency(int frequency_hz = 50){pdo_frequency = frequency_hz;};
    // PDO sync master
    void startSYNCMaster();
    void syncMasterLoop();
    void stopSYNCMaster();
    
    // Output saved readings
    void updateWheelData(const CMSG& msg);
    // Get current wheel data (thread-safe)
    std::array<WheelData, 4> getWheelData() const;
    // Check system health
    bool allWheelsHealthy() const;
private:
    bool isCANHandleValid();
};

#endif // MECABOX_H

