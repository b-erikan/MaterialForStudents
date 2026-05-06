/**
// Program for interfacing the ntcan libray. 
**/

#if(!defined(SOCKETNTCAN_H))
#define SOCKETNTCAN_H

#include "ntcan.h"

/*
Frame transmission and reception via CAN port
*/
class SocketNTCAN
{
    private:
    int net;                    // net number (can0)
    uint32_t mode;              // mode bits for canOpen()
    int32_t txqueuesize;        // maximum number of messages to transmit
    int32_t rxqueuesize;        // maximum number of messages to receive
    int32_t txtimeout;    	// timeout for transmit in ms
    int32_t rxtimeout;  	// timeout for receiving data in ms

    NTCAN_RESULT retvalue;      // return values of NTCAN Api Calls
    uint32_t baud;              // CAN baudrate, 0=1000k Bits
        
    // Separate handles for read and write
    NTCAN_HANDLE tx_handle;     // Handle for transmission
    NTCAN_HANDLE rx_handle;     // Handle for reception
    
    public:
    // set these variables as public for current version. consider put them as private and use getter/setter function to operate later.
    int rtr;
    int canID;  // CAN ID for canRead() filter
    CMSG cmsg_tx[8];            // buffer for can messages
    CMSG cmsg_rx[8];            // buffer for can messages

    // constructor
    SocketNTCAN();
    // destructor
    ~SocketNTCAN();

    // Core CAN operations
    int open();                             // Open CAN interface
    int close();                            // Close CAN interface

    // Message transmission
    int transmit_012(); // a test function for basic can network validation.
    int transmit(); // send default data 0 1 2

    // Message reception  
    int receive(CMSG &msg);                    // Non-blocking receive
    int receive(CMSG &msg, int timeout_ms);    // Receive with timeout
    
    // Add these missing methods that are crucial for CAN reception:
    int addCANFilter(uint32_t canID);       // Add CAN ID filter
    int removeCANFilter(uint32_t canID);    // Remove CAN ID filter

    // Prevent copying to avoid double-close issues
    SocketNTCAN(const SocketNTCAN&) = delete;
    SocketNTCAN& operator=(const SocketNTCAN&) = delete;

    // Status and utility methods
    bool isTxHandleValid() const { return tx_handle != NTCAN_INVALID_HANDLE; }
    bool isRxHandleValid() const { return rx_handle != NTCAN_INVALID_HANDLE; }
    NTCAN_RESULT getLastError() const { return retvalue; }
    

    // Configuration access (read-only)
    int getNet() const { return net; }
    uint32_t getBaudrate() const { return baud; }
};

#endif
