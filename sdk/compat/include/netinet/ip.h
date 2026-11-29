/* libpeos-compat: netinet/ip.h, the IPv4 header (the BSD layout). PeOS
 * has no raw sockets: the type is here for code that reads the header
 * a raw socket would give (PCSX2's ICMP session, which then cannot open). */
#pragma once
#include <stdint.h>
#include <netinet/in.h>

#define IPVERSION 4
#define IP_MAXPACKET 65535

struct ip {
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    unsigned int ip_hl : 4;   /* header length, in 32-bit words */
    unsigned int ip_v : 4;    /* version */
#else
    unsigned int ip_v : 4;
    unsigned int ip_hl : 4;
#endif
    uint8_t ip_tos;
    uint16_t ip_len;          /* total length (network order) */
    uint16_t ip_id;
    uint16_t ip_off;
#define IP_RF 0x8000
#define IP_DF 0x4000
#define IP_MF 0x2000
#define IP_OFFMASK 0x1fff
    uint8_t ip_ttl;
    uint8_t ip_p;
    uint16_t ip_sum;
    struct in_addr ip_src, ip_dst;
} __attribute__((packed));
