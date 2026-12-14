/* libpeos-compat: the system's name (busybox.c): PeOS, its version, x86_64. */
#pragma once
#define _UTSNAME_LENGTH 65
struct utsname {
    char sysname[_UTSNAME_LENGTH];
    char nodename[_UTSNAME_LENGTH];
    char release[_UTSNAME_LENGTH];
    char version[_UTSNAME_LENGTH];
    char machine[_UTSNAME_LENGTH];
    char domainname[_UTSNAME_LENGTH];
};
#ifdef __cplusplus
extern "C" {
#endif
int uname(struct utsname *u);
#ifdef __cplusplus
}
#endif
