/* libpeos-compat: net/if.h, the interface flags getifaddrs gives. */
#pragma once

#define IFNAMSIZ 16
#define IF_NAMESIZE IFNAMSIZ

#define IFF_UP 0x1
#define IFF_BROADCAST 0x2
#define IFF_LOOPBACK 0x8
#define IFF_RUNNING 0x40
#define IFF_MULTICAST 0x1000

/* The old ioctl way to list interfaces (SIOCGIFCONF and the like): the
 * types and numbers are here for the ports that compile it as a fallback,
 * but PeOS has no ioctl: they answer an error, getifaddrs is the way. */
#include <sys/socket.h>
struct ifreq {
    char ifr_name[IFNAMSIZ];
    union {
        struct sockaddr ifr_addr;
        struct sockaddr ifr_netmask;
        struct sockaddr ifr_broadaddr;
        short ifr_flags;
        int ifr_ifindex;
        int ifr_mtu;
        char ifr_pad[24];
    };
};
struct ifconf {
    int ifc_len;
    union {
        char *ifc_buf;
        struct ifreq *ifc_req;
    };
};
#define SIOCGIFCONF 0x8912
#define SIOCGIFFLAGS 0x8913
#define SIOCGIFADDR 0x8915
#define SIOCGIFNETMASK 0x891b
#define SIOCGIFMTU 0x8921
#define SIOCGIFINDEX 0x8933

#ifdef __cplusplus
extern "C" {
#endif
unsigned int if_nametoindex(const char *name);
char *if_indextoname(unsigned int index, char *name);
#ifdef __cplusplus
}
#endif
