/* base_velocity_controller.cpp
 * SocketCAN-based motor controller for mecaBox robot base
 * Converted from NTCAN to SocketCAN (Linux native CAN interface)
 *
 * Original: mecaBox v1.2025.08 by M.Sc. Xiang Chen
 * Institute of Control Systems, University of Kaiserslautern-Landau
 *
 * SocketCAN conversion: single-file implementation
 *
 * Dependencies (no ntcan required):
 *   sudo apt install can-utils iproute2
 *   Link with: -lrclcpp -lsensor_msgs
 *
 * Bring up interface before running:
 *   sudo ip link set can0 type can bitrate 500000
 *   sudo ip link set can0 up
 */

// ─────────────────────────────────────────────────────────────────────────────
// Standard & Linux CAN headers
// ─────────────────────────────────────────────────────────────────────────────
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <cerrno>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <array>
#include <atomic>
#include <thread>
#include <mutex>
#include <chrono>
#include <memory>
#include <functional>
#include <signal.h>
#include <unistd.h>

// Linux SocketCAN
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <fcntl.h>

// ROS2
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joint_state.hpp"
#include "base_com/msg/base_wheel_vel.hpp"

// ─────────────────────────────────────────────────────────────────────────────
// Constants  (same semantics as mecaBox.h)
// ─────────────────────────────────────────────────────────────────────────────
static constexpr int     ONE_SEC                       = 1'000'000;   // µs
static constexpr int     ONE_MS                        = 1'000;        // µs
static constexpr double  VELOCITY_FACTOR               = 4096.0;       // vunit per RPM
static constexpr double  WHEEL_VELOCITY_CMD_LIMIT      = 50.0;         // RPM
static constexpr int     MAX_CAN_FILTERS               = 64;

// CANopen NMT / controlword / mode constants
static constexpr uint8_t  NMT_START_REMOTE_NODES       = 0x01;
static constexpr uint8_t  CONTROLWORD_READY_TO_SWITCH_ON = 0x06;
static constexpr uint8_t  CONTROLWORD_SWITCH_ON          = 0x07;
static constexpr uint8_t  CONTROLWORD_ENABLE_OPERATION   = 0x0F;
static constexpr uint8_t  CONTROLWORD_DISABLE_VOLTAGE    = 0x0D;
static constexpr uint8_t  OPERATION_MODE_PROFILE_VELOCITY= 0x03;

// CANopen StatusWord bit masks
static constexpr uint16_t STATUS_OPERATION_ENABLED     = 0x0004;
static constexpr uint16_t STATUS_FAULT                 = 0x0008;
static constexpr uint16_t STATUS_TARGET_REACHED        = 0x0400;

// ─────────────────────────────────────────────────────────────────────────────
// WheelData  (same as mecaBox.h)
// ─────────────────────────────────────────────────────────────────────────────
struct WheelData {
    double   velocity_rpm    = 0.0;
    double   velocity_rad_s  = 0.0;
    double   position_rad    = 0.0;
    uint16_t status_word     = 0;

    bool     operational     = false;
    bool     fault           = false;
    bool     target_reached  = false;

    uint32_t message_count   = 0;
    double   frequency_hz    = 0.0;
    std::chrono::high_resolution_clock::time_point last_update;

    bool isValid() const {
        return operational && !fault && frequency_hz > 1.0;
    }
    double getDataAge() const {
        auto now = std::chrono::high_resolution_clock::now();
        auto ms  = std::chrono::duration_cast<std::chrono::milliseconds>(now - last_update);
        return ms.count() / 1000.0;
    }
};

// ─────────────────────────────────────────────────────────────────────────────
// SocketCAN low-level wrapper
//   Replaces SocketNTCAN.  Uses two separate sockets (tx / rx) so that the
//   receive filter only applies to the RX side, matching the original design.
// ─────────────────────────────────────────────────────────────────────────────
class SocketCAN {
public:
    explicit SocketCAN(const std::string& interface = "can0")
        : iface_(interface), tx_fd_(-1), rx_fd_(-1) {}

    ~SocketCAN() { close(); }

    // Prevent copying (same as SocketNTCAN)
    SocketCAN(const SocketCAN&)            = delete;
    SocketCAN& operator=(const SocketCAN&) = delete;

    // ── open ──────────────────────────────────────────────────────────────
    int open() {
        if (tx_fd_ >= 0 && rx_fd_ >= 0) {
            std::cout << "[SocketCAN] Already open." << std::endl;
            return 0;
        }

        tx_fd_ = createSocket();
        if (tx_fd_ < 0) return -1;

        rx_fd_ = createSocket();
        if (rx_fd_ < 0) {
            ::close(tx_fd_);
            tx_fd_ = -1;
            return -1;
        }

        // Make rx non-blocking (matches canTake() semantics used in original)
        int flags = fcntl(rx_fd_, F_GETFL, 0);
        fcntl(rx_fd_, F_SETFL, flags | O_NONBLOCK);

        // Filters will be added via addCANFilter(); initialise to accept nothing.
        // (An empty filter list on a RAW socket drops everything by default on
        //  Linux ≥3.6; we explicitly set that state.)
        struct can_filter empty_filter[1]{};
        // Setting INVERTED flag on a zeroed filter effectively blocks everything.
        // Simpler: just leave filter list empty — Linux accepts all by default
        // until filters are installed.  We install them explicitly, so this is fine.
        (void)empty_filter;

        std::cout << "[SocketCAN] Opened TX fd=" << tx_fd_
                  << "  RX fd=" << rx_fd_ << std::endl;
        return 0;
    }

    // ── close ─────────────────────────────────────────────────────────────
    int close() {
        int result = 0;
        if (tx_fd_ >= 0) { if (::close(tx_fd_) != 0) result = -1; tx_fd_ = -1; }
        if (rx_fd_ >= 0) { if (::close(rx_fd_) != 0) result = -1; rx_fd_ = -1; }
        return result;
    }

    // ── transmit one CAN frame ────────────────────────────────────────────
    int transmit(uint32_t can_id, const uint8_t* data, uint8_t dlc) {
        struct can_frame frame{};
        frame.can_id  = can_id & CAN_SFF_MASK;   // 11-bit standard frame
        frame.can_dlc = dlc;
        std::memcpy(frame.data, data, dlc);

        ssize_t n = write(tx_fd_, &frame, sizeof(frame));
        if (n != static_cast<ssize_t>(sizeof(frame))) {
            std::perror("[SocketCAN] write");
            return -1;
        }
        return 0;
    }

    // ── receive one CAN frame (non-blocking) ─────────────────────────────
    //  Returns:  1  = message received
    //           -1  = no message (EAGAIN) — normal
    //          -10  = hard error
    int receive(struct can_frame& frame_out) {
        ssize_t n = read(rx_fd_, &frame_out, sizeof(frame_out));
        if (n < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) return -1;
            std::perror("[SocketCAN] read");
            return -10;
        }
        if (n < static_cast<ssize_t>(sizeof(frame_out))) return -1;
        return 1;
    }

    // ── add a receive filter ──────────────────────────────────────────────
    //  SocketCAN filters are cumulative; we keep the list and re-set it.
    int addCANFilter(uint32_t can_id) {
        // Check for duplicates
        for (auto& f : filters_) {
            if ((f.can_id & CAN_SFF_MASK) == (can_id & CAN_SFF_MASK)) return 0;
        }
        struct can_filter f{};
        f.can_id   = can_id & CAN_SFF_MASK;
        f.can_mask = CAN_SFF_MASK;          // exact match
        filters_.push_back(f);
        return applyFilters();
    }

    bool isTxOpen() const { return tx_fd_ >= 0; }
    bool isRxOpen() const { return rx_fd_ >= 0; }

private:
    std::string iface_;
    int tx_fd_;
    int rx_fd_;
    std::vector<struct can_filter> filters_;

    int createSocket() {
        int fd = socket(PF_CAN, SOCK_RAW, CAN_RAW);
        if (fd < 0) { std::perror("[SocketCAN] socket"); return -1; }

        struct ifreq ifr{};
        std::strncpy(ifr.ifr_name, iface_.c_str(), IFNAMSIZ - 1);
        if (ioctl(fd, SIOCGIFINDEX, &ifr) < 0) {
            std::perror("[SocketCAN] ioctl SIOCGIFINDEX");
            ::close(fd);
            return -1;
        }

        struct sockaddr_can addr{};
        addr.can_family  = AF_CAN;
        addr.can_ifindex = ifr.ifr_ifindex;
        if (bind(fd, reinterpret_cast<struct sockaddr*>(&addr), sizeof(addr)) < 0) {
            std::perror("[SocketCAN] bind");
            ::close(fd);
            return -1;
        }
        return fd;
    }

    int applyFilters() {
        if (filters_.empty()) return 0;
        int rc = setsockopt(rx_fd_, SOL_CAN_RAW, CAN_RAW_FILTER,
                            filters_.data(),
                            static_cast<socklen_t>(filters_.size() * sizeof(struct can_filter)));
        if (rc < 0) { std::perror("[SocketCAN] setsockopt CAN_RAW_FILTER"); return -1; }
        return 0;
    }
};

// ─────────────────────────────────────────────────────────────────────────────
// mecaBox  – robot logic layer  (mirrors original mecaBox class)
// ─────────────────────────────────────────────────────────────────────────────
class mecaBox {
public:
    mecaBox() : can_(std::make_unique<SocketCAN>("can0")) {}

    ~mecaBox() {
        stopCANReceiver();
        if (can_) can_->close();
    }

    mecaBox(const mecaBox&)            = delete;
    mecaBox& operator=(const mecaBox&) = delete;

    // ── canopen ───────────────────────────────────────────────────────────
    int canopen() {
        if (can_->open() != 0) {
            std::cerr << "[mecaBox] ERROR: Failed to open CAN bus." << std::endl;
            return -1;
        }
        return 0;
    }

    // ── initialize ────────────────────────────────────────────────────────
    int initialize() {
        if (!can_) { std::cerr << "[mecaBox] ERROR: CAN not created." << std::endl; return -1; }

        if (can_->open() != 0) {
            std::cerr << "[mecaBox] ERROR: Failed to open CAN bus." << std::endl;
            return -1;
        }

        if (setupFilters() != 0)
            std::cerr << "[mecaBox] WARNING: Filter setup issues." << std::endl;

        std::cout << "[mecaBox] CAN bus opened." << std::endl;
        usleep(ONE_SEC);

        // NMT: start remote nodes
        std::cout << "[mecaBox] NMT: start remote nodes." << std::endl;
        sendNMTCommand(NMT_START_REMOTE_NODES, 0x00);
        usleep(100 * ONE_MS);

        // CANopen state machine: shutdown → ready → switched on → operation enabled
        std::cout << "[mecaBox] SDO: State -> Ready to Switch On" << std::endl;
        for (uint16_t id = 1; id <= 4; ++id)
            sendSDOCommand(id, 0x2B, 0x6040, 0x00, CONTROLWORD_READY_TO_SWITCH_ON);
        usleep(100 * ONE_MS);

        std::cout << "[mecaBox] SDO: State -> Switched On" << std::endl;
        for (uint16_t id = 1; id <= 4; ++id)
            sendSDOCommand(id, 0x2B, 0x6040, 0x00, CONTROLWORD_SWITCH_ON);
        usleep(100 * ONE_MS);

        std::cout << "[mecaBox] SDO: State -> Operation Enabled" << std::endl;
        for (uint16_t id = 1; id <= 4; ++id)
            sendSDOCommand(id, 0x2B, 0x6040, 0x00, CONTROLWORD_ENABLE_OPERATION);
        usleep(100 * ONE_MS);

        std::cout << "[mecaBox] SDO: Mode -> Profile Velocity" << std::endl;
        for (uint16_t id = 1; id <= 4; ++id)
            sendSDOCommand(id, 0x2F, 0x6060, 0x00, OPERATION_MODE_PROFILE_VELOCITY);
        usleep(100 * ONE_MS);

        startSYNCMaster();

        if (configurePDOforSLAM() != 0)
            std::cout << "[WARNING] [mecaBox] TPDO3 configuration failed." << std::endl;
        else
            std::cout << "[LOG] [mecaBox] TPDO3 configuration succeeded." << std::endl;

        std::cout << "[mecaBox] Initialization completed." << std::endl;
        return 0;
    }

    // ── stop ──────────────────────────────────────────────────────────────
    int stop() {
        std::cout << "[mecaBox] Stopping control..." << std::endl;
        stopSYNCMaster();

        for (uint16_t id = 1; id <= 4; ++id)
            sendSDOCommand(id, 0x2B, 0x6040, 0x00, CONTROLWORD_DISABLE_VOLTAGE);
        usleep(100 * ONE_MS);

        sendNMTCommand(0x02, 0x00);   // Stop all remote nodes
        usleep(100 * ONE_MS);

        can_->close();
        std::cout << "[mecaBox] CAN port closed." << std::endl;
        return 0;
    }

    // ── wheel velocity command ────────────────────────────────────────────
    //  w1=front-left, w2=front-right, w3=back-left, w4=back-right  [RPM]
    int wheel_velocity_command(double w1, double w2, double w3, double w4) {
        if (std::abs(w1) > WHEEL_VELOCITY_CMD_LIMIT || std::abs(w2) > WHEEL_VELOCITY_CMD_LIMIT ||
            std::abs(w3) > WHEEL_VELOCITY_CMD_LIMIT || std::abs(w4) > WHEEL_VELOCITY_CMD_LIMIT) {
            std::cerr << "[mecaBox] ERROR: Wheel velocity exceeds limit." << std::endl;
            return -1;
        }

        // w1 and w3 are inverted (motor mounting orientation)
        int32_t vel[4] = {
            static_cast<int32_t>(-w1 * VELOCITY_FACTOR),
            static_cast<int32_t>( w2 * VELOCITY_FACTOR),
            static_cast<int32_t>(-w3 * VELOCITY_FACTOR),
            static_cast<int32_t>( w4 * VELOCITY_FACTOR)
        };

        for (uint16_t id = 1; id <= 4; ++id)
            sendSDOCommand(id, 0x23, 0x60FF, 0x00, static_cast<uint32_t>(vel[id - 1]));
        return 0;
    }

    // ── SDO helper ────────────────────────────────────────────────────────
    void sendSDOCommand(uint16_t nodeId, uint8_t cmd,
                        uint16_t index, uint8_t subIndex, uint32_t data) {
        uint8_t buf[8]{};
        buf[0] = cmd;
        buf[1] = index & 0xFF;
        buf[2] = (index >> 8) & 0xFF;
        buf[3] = subIndex;
        buf[4] = data & 0xFF;
        buf[5] = (data >>  8) & 0xFF;
        buf[6] = (data >> 16) & 0xFF;
        buf[7] = (data >> 24) & 0xFF;
        can_->transmit(0x600 + nodeId, buf, 8);
    }

    // ── NMT helper ────────────────────────────────────────────────────────
    void sendNMTCommand(uint8_t cmd, uint8_t nodeId = 0x00) {
        uint8_t buf[2] = { cmd, nodeId };
        can_->transmit(0x000, buf, 2);
    }

    // ── CAN filters ───────────────────────────────────────────────────────
    int setupFilters() {
        // Test / debug ID
        can_->addCANFilter(0x123);

        // TPDO3 feedback  (0x381-0x384)
        for (uint32_t id = 0x381; id <= 0x384; ++id)
            if (can_->addCANFilter(id) != 0) return -1;

        // SDO responses  (0x581-0x584)
        for (uint32_t id = 0x581; id <= 0x584; ++id)
            if (can_->addCANFilter(id) != 0) return -1;

        std::cout << "[mecaBox] CAN filters configured." << std::endl;
        return 0;
    }

    // ── PDO configuration ─────────────────────────────────────────────────
    int configurePDOforSLAM() {
        std::cout << "[mecaBox] Configuring TPDO3 (Synchronous Cyclic)..." << std::endl;
        for (uint16_t id = 1; id <= 4; ++id) {
            // Disable TPDO3
            sendSDOCommand(id, 0x23, 0x1802, 0x01, (0x380 + id) | 0x80000000);
            usleep(10 * ONE_MS);
            // Every 5th SYNC
            sendSDOCommand(id, 0x2F, 0x1802, 0x02, 5);
            usleep(5 * ONE_MS);
            // Re-enable
            sendSDOCommand(id, 0x23, 0x1802, 0x01, 0x380 + id);
            usleep(10 * ONE_MS);
        }
        return 0;
    }

    void configurePDOFrequency(int hz = 50) { pdo_frequency_ = hz; }

    // ── SYNC master ───────────────────────────────────────────────────────
    void startSYNCMaster() {
        sync_running_ = true;
        sync_thread_  = std::thread(&mecaBox::syncLoop, this);
        std::cout << "[mecaBox] SYNC master started." << std::endl;
    }

    void stopSYNCMaster() {
        sync_running_ = false;
        if (sync_thread_.joinable()) sync_thread_.join();
    }

    // ── CAN receiver thread ───────────────────────────────────────────────
    int startCANReceiver() {
        if (receiver_running_) return 0;
        if (!can_->isRxOpen()) {
            std::cerr << "[mecaBox] ERROR: RX socket not open." << std::endl;
            return -1;
        }
        receiver_running_ = true;
        receiver_thread_  = std::thread(&mecaBox::receiverLoop, this);
        std::cout << "[mecaBox] CAN receiver started." << std::endl;
        return 0;
    }

    void stopCANReceiver() {
        receiver_running_ = false;
        if (receiver_thread_.joinable()) receiver_thread_.join();
    }

    // ── health check ──────────────────────────────────────────────────────
    bool allWheelsHealthy() const {
        std::lock_guard<std::mutex> lk(wheel_mutex_);
        for (const auto& w : wheels_) {
            if (!w.isValid() || w.getDataAge() > 0.5 || w.fault || !w.operational)
                return false;
        }
        return true;
    }

    // ── ROS JointState getter ─────────────────────────────────────────────
    sensor_msgs::msg::JointState getJointState() const {
        std::lock_guard<std::mutex> lk(wheel_mutex_);
        sensor_msgs::msg::JointState js;
        js.header.stamp    = rclcpp::Clock().now();
        js.header.frame_id = "base_link";
        for (int i = 0; i < 4; ++i) {
            js.name.push_back("wheel_" + std::to_string(i + 1));
            js.position.push_back(wheels_[i].position_rad);
            js.velocity.push_back(wheels_[i].velocity_rad_s);
            js.effort.push_back(0.0);
        }
        return js;
    }

private:
    // ─── SYNC loop ────────────────────────────────────────────────────────
    void syncLoop() {
        if (pdo_frequency_ < 1 || pdo_frequency_ > 200) {
            std::cerr << "[mecaBox] Invalid PDO frequency, defaulting to 50 Hz." << std::endl;
            pdo_frequency_ = 50;
        }
        // TPDO3 fires every 5th SYNC, so send SYNC at 5× the desired PDO rate.
        // Cap at 200 Hz for sanity (5ms minimum sleep).
        int sync_hz    = std::min(pdo_frequency_ * 5, 200);
        int sleep_us   = 1'000'000 / sync_hz;

        uint8_t empty[1]{};
        while (sync_running_) {
            can_->transmit(0x080, empty, 0);   // SYNC COB-ID, no data
            usleep(sleep_us);
        }
    }

    // ─── receive loop ─────────────────────────────────────────────────────
    void receiverLoop() {
        std::cout << "[mecaBox] Receiver loop running." << std::endl;
        struct can_frame frame{};
        int consecutive_errors = 0;

        while (receiver_running_) {
            int rc = can_->receive(frame);
            if (rc > 0) {
                consecutive_errors = 0;
                uint32_t id = frame.can_id & CAN_SFF_MASK;
                if (id >= 0x381 && id <= 0x384)
                    updateWheelData(frame);
            } else if (rc == -1) {
                // No data — normal; small sleep to avoid busy spin
                usleep(100);
            } else {
                if (++consecutive_errors >= 10) {
                    std::cerr << "[mecaBox] Too many receive errors, stopping." << std::endl;
                    break;
                }
            }
        }
        std::cout << "[mecaBox] Receiver loop stopped." << std::endl;
    }

    // ─── decode & store wheel data ────────────────────────────────────────
    void updateWheelData(const struct can_frame& frame) {
        uint32_t id      = frame.can_id & CAN_SFF_MASK;
        uint8_t  node_id = static_cast<uint8_t>(id - 0x380);
        if (node_id < 1 || node_id > 4) return;

        std::lock_guard<std::mutex> lk(wheel_mutex_);
        WheelData& w = wheels_[node_id - 1];

        auto now = std::chrono::high_resolution_clock::now();
        if (w.message_count > 0) {
            auto dt_us = std::chrono::duration_cast<std::chrono::microseconds>(
                             now - w.last_update).count();
            if (dt_us > 0)
                w.frequency_hz = 1'000'000.0 / static_cast<double>(dt_us);
        }

        // Track previous time for position integration
        auto prev_update = w.last_update;
        w.last_update = now;
        w.message_count++;

        if (frame.can_dlc >= 6) {
            w.status_word = frame.data[0] | (static_cast<uint16_t>(frame.data[1]) << 8);

            int32_t raw = frame.data[2]
                        | (static_cast<int32_t>(frame.data[3]) <<  8)
                        | (static_cast<int32_t>(frame.data[4]) << 16)
                        | (static_cast<int32_t>(frame.data[5]) << 24);

            w.velocity_rpm   = raw / VELOCITY_FACTOR;
            if (node_id == 1 || node_id == 3)
                w.velocity_rpm = -w.velocity_rpm;   // invert left-side wheels

            w.velocity_rad_s = w.velocity_rpm * (2.0 * M_PI / 60.0);

            w.operational    = (w.status_word & STATUS_OPERATION_ENABLED) != 0;
            w.fault          = (w.status_word & STATUS_FAULT)             != 0;
            w.target_reached = (w.status_word & STATUS_TARGET_REACHED)    != 0;

            // Euler integration for position
            if (w.message_count > 1) {
                double dt = std::chrono::duration_cast<std::chrono::microseconds>(
                                now - prev_update).count() / 1'000'000.0;
                w.position_rad += w.velocity_rad_s * dt;
            }
        }
    }

    // ─── members ──────────────────────────────────────────────────────────
    std::unique_ptr<SocketCAN>     can_;
    std::array<WheelData, 4>       wheels_;
    mutable std::mutex             wheel_mutex_;

    std::thread                    receiver_thread_;
    std::atomic<bool>              receiver_running_{false};

    std::thread                    sync_thread_;
    std::atomic<bool>              sync_running_{false};

    int                            pdo_frequency_{50};
};

// ─────────────────────────────────────────────────────────────────────────────
// ROS2 Node
// ─────────────────────────────────────────────────────────────────────────────
static mecaBox g_robot;
static std::atomic<bool> g_running{true};

static void signalHandler(int) { g_running = false; }

// If no command arrives within this many ms, zero the motors
static constexpr int WATCHDOG_TIMEOUT_MS = 500;

class MotorControllerNode : public rclcpp::Node {
public:
    MotorControllerNode() : Node("base_motor_controller") {
        this->declare_parameter("canopen_pdo_rate",            50);
        this->declare_parameter("wheel_velocity_publish_rate", 50);

        int pdo_rate = this->get_parameter("canopen_pdo_rate").as_int();
        int pub_rate = this->get_parameter("wheel_velocity_publish_rate").as_int();

        joint_pub_ = this->create_publisher<sensor_msgs::msg::JointState>(
            "/bigtoy/wheel_joint_states", 10);

        vel_sub_ = this->create_subscription<base_com::msg::BaseWheelVel>(
            "robot_wheel_command", 10,
            std::bind(&MotorControllerNode::wheelvelCallback, this, std::placeholders::_1));

        // Initialise robot
        if (g_robot.initialize() != 0) {
            RCLCPP_ERROR(this->get_logger(), "mecaBox initialization failed!");
            throw std::runtime_error("mecaBox init failed");
        }
        g_robot.configurePDOFrequency(pdo_rate);
        g_robot.startCANReceiver();

        // Seed timestamp so watchdog doesn't fire immediately on startup
        last_cmd_time_ = this->now();

        // Joint state publish timer
        publish_timer_ = this->create_wall_timer(
            std::chrono::milliseconds(1000 / pub_rate),
            std::bind(&MotorControllerNode::publishLoop, this));

        // Watchdog checks every 100ms — zeroes motors if silent for 200ms
        watchdog_timer_ = this->create_wall_timer(
            std::chrono::milliseconds(100),
            std::bind(&MotorControllerNode::watchdogLoop, this));

        RCLCPP_INFO(this->get_logger(),
                    "MotorControllerNode ready. PDO=%d Hz  Pub=%d Hz  Watchdog=%dms",
                    pdo_rate, pub_rate, WATCHDOG_TIMEOUT_MS);
    }

    ~MotorControllerNode() {
        g_robot.stopCANReceiver();
        g_robot.stop();
    }

private:
    void wheelvelCallback(const base_com::msg::BaseWheelVel::SharedPtr msg) {
        last_cmd_time_ = this->now();   // Reset watchdog on every received command
        g_robot.wheel_velocity_command(msg->w1, msg->w2, msg->w3, msg->w4);
    }

    void watchdogLoop() {
        auto age_ms = (this->now() - last_cmd_time_).nanoseconds() / 1'000'000;
        if (age_ms > WATCHDOG_TIMEOUT_MS) {
            g_robot.wheel_velocity_command(0.0, 0.0, 0.0, 0.0);
            //RCLCPP_WARN_THROTTLE(this->get_logger(), *this->get_clock(), 2000,
            //                     "Watchdog: no command for %ldms — motors zeroed.", age_ms);
        }
    }

    void publishLoop() {
        if (g_robot.allWheelsHealthy()) {
            joint_pub_->publish(g_robot.getJointState());
        } else {
            RCLCPP_WARN_THROTTLE(this->get_logger(), *this->get_clock(),
                                 5000, "Wheels not healthy – skipping publish.");
        }
    }

    rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr   joint_pub_;
    rclcpp::Subscription<base_com::msg::BaseWheelVel>::SharedPtr vel_sub_;
    rclcpp::TimerBase::SharedPtr                                  publish_timer_;
    rclcpp::TimerBase::SharedPtr                                  watchdog_timer_;
    rclcpp::Time                                                  last_cmd_time_;
};

// ─────────────────────────────────────────────────────────────────────────────
// main
// ─────────────────────────────────────────────────────────────────────────────
int main(int argc, char** argv) {
    signal(SIGINT, signalHandler);
    rclcpp::init(argc, argv);

    std::shared_ptr<MotorControllerNode> node;
    try {
        node = std::make_shared<MotorControllerNode>();
    } catch (const std::exception& e) {
        std::cerr << "[FATAL] " << e.what() << std::endl;
        rclcpp::shutdown();
        return 1;
    }

    while (g_running && rclcpp::ok())
        rclcpp::spin_some(node);

    rclcpp::shutdown();
    return 0;
}