#ifndef FIREWALL_H
#define FIREWALL_H

#include "wifi.h"

typedef enum {
    FIREWALL_ALLOW,
    FIREWALL_DROP
} firewall_action_t;

typedef struct {
    uint8_t blocked_ip[4];
    int is_active;
} firewall_rule_t;

// Security rules enforcement functions
void firewall_init(void);
int firewall_add_block_rule(uint8_t ip[4]);
firewall_action_t firewall_filter_packet(const network_packet_t* packet);

#endif
