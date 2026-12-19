/* libpeos-compat: the address of a local socket, for code that names one
 * (GCC's SARIF output to a socket). PeOS has no named local sockets:
 * socket() with AF_UNIX fails (EAFNOSUPPORT). AF_UNIX is in <sys/socket.h>
 * since 1.0.0 phase 13 (GLib's GIO); socketpair over PeOS's channels is
 * docs/webkit-port-plan.md, phase 1. */
#pragma once
#include <sys/socket.h>

#ifndef AF_UNIX
#define AF_UNIX 1
#endif
#ifndef AF_LOCAL
#define AF_LOCAL AF_UNIX
#endif
#ifndef PF_UNIX
#define PF_UNIX AF_UNIX
#endif

struct sockaddr_un {
    sa_family_t sun_family;
    char sun_path[108];
};
