#ifndef WIFI_H
#define WIFI_H

#include <stdint.h>
#include <stddef.h>

#define MAX_PACKET_SIZE 1514  // Standard Maximum Transmission Unit (MTU) size

typedef enum {
    WIFI_DISCONNECTED,
    WIFI_SCANNING,
    WIFI_AUTHENTICATING,
    WIFI_CONNECTED
} wifi_state_t;

// Representation of a raw Ethernet/Wi-Fi frame structure
typedef struct {
    uint8_t dest_mac[6];
    uint8_t src_mac[6];
    uint16_t ether_type;
    uint8_t payload[MAX_PACKET_SIZE - 14];
    size_t length;
} network_packet_t;

// Wi-Fi operational management functions
void wifi_init(void);
void wifi_connect(const char* ssid, const char* password);
int wifi_transmit_packet(network_packet_t* packet);
int wifi_receive_packet(network_packet_t* packet);
wifi_state_t wifi_get_state(void);

#endif
