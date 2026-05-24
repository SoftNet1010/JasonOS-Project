#include "firewall.h"

#define MAX_RULES 16
static firewall_rule_t rule_table[MAX_RULES];

void firewall_init(void) {
    for (int i = 0; i < MAX_RULES; i++) {
        rule_table[i].is_active = 0;
    }
}

int firewall_add_block_rule(uint8_t ip[4]) {
    for (int i = 0; i < MAX_RULES; i++) {
        if (!rule_table[i].is_active) {
            rule_table[i].blocked_ip[0] = ip[0];
            rule_table[i].blocked_ip[1] = ip[1];
            rule_table[i].blocked_ip[2] = ip[2];
            rule_table[i].blocked_ip[3] = ip[3];
            rule_table[i].is_active = 1;
            return 0; // Rule added successfully
        }
    }
    return -1; // Security routing rule array capacity full
}

firewall_action_t firewall_filter_packet(const network_packet_t* packet) {
    if (packet == NULL) return FIREWALL_DROP;

    // Check if packet is IPv4 (EtherType 0x0800)
    if (packet->ether_type == 0x0800) {
        // Offset 12 inside standard IPv4 packet payloads maps to the Source IP address field
        uint8_t src_ip[4] = {
            packet->payload[12],
            packet->payload[13],
            packet->payload[14],
            packet->payload[15]
        };

        // Screen the incoming sender against your active ban rules
        for (int i = 0; i < MAX_RULES; i++) {
            if (rule_table[i].is_active) {
                if (src_ip[0] == rule_table[i].blocked_ip[0] &&
                    src_ip[1] == rule_table[i].blocked_ip[1] &&
                    src_ip[2] == rule_table[i].blocked_ip[2] &&
                    src_ip[3] == rule_table[i].blocked_ip[3]) {
                    
                    return FIREWALL_DROP; // Match found: reject instantly
                }
            }
        }
    }

    return FIREWALL_ALLOW; // Safe packet clear to proceed
}
