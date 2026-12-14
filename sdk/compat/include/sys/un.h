/* libpeos-compat: the address of a local socket, for code that names one
 * (GCC's SARIF output to a socket). PeOS has no local sockets: socket()
 * with AF_UNIX fails (EAFNOSUPPORT). AF_UNIX is defined here only, not in
 * <sys/socket.h>: its absence there tells ports (OpenSSL) not to look for
 * local sockets. */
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
