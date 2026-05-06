// Program for interfacing the ntcan libray. 

#include <iostream>
#include "SocketNTCAN.h"

SocketNTCAN::SocketNTCAN(){
    net = 0; // can0
    mode = 0; // mode of the port
    txqueuesize = 8; 
    rxqueuesize = 8;
    txtimeout = 100;
    rxtimeout = 1000; 
    baud = 2; // bitmask, 0 = 1000 kBit/s
    rtr = 0; // rtr frame: 0 = dominant in data frame

    // Initialize handle to invalid state
    rx_handle = NTCAN_INVALID_HANDLE;  
    tx_handle = NTCAN_INVALID_HANDLE;
    retvalue = NTCAN_SUCCESS;       // Initialize retvalue too
}

SocketNTCAN::~SocketNTCAN(){
    std::cout << "[DESTRUCTOR] SocketNTCAN destructor called!" << std::endl;
    std::cout << "TX Handle: " << tx_handle << ", RX Handle: " << rx_handle << std::endl;
    
    // Close TX handle
    if (tx_handle != NTCAN_INVALID_HANDLE) {
        std::cout << "Closing CAN TX port with handle " << tx_handle << "..." << std::endl;
        retvalue = canClose(tx_handle);
        if (retvalue != NTCAN_SUCCESS) {
            std::cout << "canClose(TX) failed with error " << retvalue << std::endl;
        } else {
            std::cout << "canClose(TX) returned ok!" << std::endl;
        }
        tx_handle = NTCAN_INVALID_HANDLE;
    } else {
        std::cout << "TX Handle already invalid, not closing." << std::endl;
    }
    
    // Close RX handle
    if (rx_handle != NTCAN_INVALID_HANDLE) {
        std::cout << "Closing CAN RX port with handle " << rx_handle << "..." << std::endl;
        retvalue = canClose(rx_handle);
        if (retvalue != NTCAN_SUCCESS) {
            std::cout << "canClose(RX) failed with error " << retvalue << std::endl;
        } else {
            std::cout << "canClose(RX) returned ok!" << std::endl;
        }
        rx_handle = NTCAN_INVALID_HANDLE;
    } else {
        std::cout << "RX Handle already invalid, not closing." << std::endl;
    }
        
    std::cout << "[DESTRUCTOR] SocketNTCAN destructor finished." << std::endl;
}
// Open up the CAN port and assign the handles for data trasmission and reception
// Note that you cannot use the same handle for both tx and rx! 
int SocketNTCAN::open()
{
    // Check if handles are already open
    if (tx_handle != NTCAN_INVALID_HANDLE && rx_handle != NTCAN_INVALID_HANDLE) {
        std::cout << " [INFO] [SocketNTCAN::open] CAN handles already open (TX: " << tx_handle 
                  << ", RX: " << rx_handle << ")" << std::endl;
        return 0; // Already open, return success
    }

    // Open handle for transmission
    retvalue = canOpen(net, mode, txqueuesize, 0, txtimeout, 0, &tx_handle);
    if (retvalue != NTCAN_SUCCESS) {
        printf("[INFO] [SocketNTCAN::open] Error opening TX handle: %d\n", retvalue);
        return -1;
    }

    // Open handle for reception  
    retvalue = canOpen(net, mode, 0, rxqueuesize, 0, rxtimeout, &rx_handle);
    if (retvalue != NTCAN_SUCCESS) {
        printf("[INFO] [SocketNTCAN::open] Error opening RX handle: %d\n", retvalue);
        canClose(tx_handle);  // Clean up TX handle
        tx_handle = NTCAN_INVALID_HANDLE;
        return -1;
    }

    // Set baudrate on both handles (or just one if they share the same physical interface)
    retvalue = canSetBaudrate(tx_handle, baud);
    if (retvalue != NTCAN_SUCCESS) {
        printf("[INFO] [SocketNTCAN::open] Error setting TX baudrate: %d\n", retvalue);
        close();
        return -1;
    }

    return 0;
}

// close the CAN interface
int SocketNTCAN::close()
{
    int result = 0;
    
    if (tx_handle != NTCAN_INVALID_HANDLE) {
        if (canClose(tx_handle) != NTCAN_SUCCESS) {
            result = -1;
        }
        tx_handle = NTCAN_INVALID_HANDLE;
    }
    
    if (rx_handle != NTCAN_INVALID_HANDLE) {
        if (canClose(rx_handle) != NTCAN_SUCCESS) {
            result = -1;
        }
        rx_handle = NTCAN_INVALID_HANDLE;
    }
    
    return result;
}


// Send data saved in the cmsg_tx variable.
int SocketNTCAN::transmit()
{
    if (tx_handle == NTCAN_INVALID_HANDLE) {
        printf("CRITICAL: Attempted to transmit with INVALID HANDLE!\n");
        return -275;
    }
    int32_t len = 1;
    retvalue = canSend(tx_handle, cmsg_tx, &len);
    if (retvalue != NTCAN_SUCCESS) {
        printf("Error sending: %d\n", retvalue);
        return -1;
    }
    return 0;
}
// A test function for basic can network validation.
int SocketNTCAN::transmit_012(){
    // initialize first message buffer 
    // CAN id = 0, len = 3, and data0 - data2 = 0,1,2
    cmsg_tx[0].id = 0x00;
    cmsg_tx[0].len = 0x03; 
    cmsg_tx[0].len |= cmsg_tx[0].len + (rtr<<4);
    for (int i = 0; i<3; i++)
        cmsg_tx[0].data[i] = i;
    int len = 1;  // number of valid messages in cmsg buffer
    retvalue = canWrite(tx_handle, &cmsg_tx[0], &len, NULL);

    if(retvalue != NTCAN_SUCCESS){
        std::cout << "canWrite() failed with error " << retvalue << std::endl;
        return -1;
    }
    else
        std::cout << "canWrite() returned ok!" << std::endl;
    return 0;
    //
}

// Data reception
int SocketNTCAN::receive(CMSG &msg) {
    // Check handle validity first

    if (rx_handle == NTCAN_INVALID_HANDLE) {
        std::cout << "ERROR: Cannot receive - RX handle is invalid!" << std::endl;
        return -1;
    }
    
    int32_t len = 1;
    // Use canTake for non-blocking PDO reception
    retvalue = canTake(rx_handle, &msg, &len);
    if (retvalue == NTCAN_RX_TIMEOUT) {
        return -1; // No message available right now (normal)
    }
    else if (retvalue != NTCAN_SUCCESS) {
        std::cout << "canTake() failed with error " << retvalue << std::endl;
        return -10;
    }
    else if (len == 0) {
        return -1; // No message
    }
    
    return len; // Successfully received message(s)
}


// Add CAN ID filters 
// the interface only receives messages with the canID that is added to this filter. 
int SocketNTCAN::addCANFilter(uint32_t canID)
{
    retvalue = canIdAdd(rx_handle, canID);
    return (retvalue == NTCAN_SUCCESS) ? 0 : -1;
}

// Add method to remove CAN ID filters
int SocketNTCAN::removeCANFilter(uint32_t canID) {
    retvalue = canIdDelete(rx_handle, canID);
    if (retvalue != NTCAN_SUCCESS) {
        std::cout << "canIdDelete() failed with error " << retvalue << " for ID: 0x" 
                  << std::hex << canID << std::dec << std::endl;
        return -1;
    }
    std::cout << "Removed CAN filter for ID: 0x" << std::hex << canID << std::dec << std::endl;
    return 0;
}

// Optional: Receive with specific timeout
int SocketNTCAN::receive(CMSG &msg, int timeout_ms) {
    // Temporarily change the timeout for this handle
    int32_t len = 1;
    
    // Note: NTCAN timeout is usually set during canOpen(), 
    // so this might need different implementation depending on your NTCAN version
    retvalue = canRead(rx_handle, &msg, &len, NULL);
    
    if (retvalue == NTCAN_RX_TIMEOUT) {
        return -1; // Timeout
    }
    else if (retvalue != NTCAN_SUCCESS) {
        std::cout << "canRead() with timeout failed with error " << retvalue << std::endl;
        return -1;
    }
    else if (len == 0) {
        return -1; // No message
    }
    
    return 0;
}



