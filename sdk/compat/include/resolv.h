/* <resolv.h> for the ports (GLib's GIO, 1.0.0 phase 13): PeOS resolves
 * names through netd (getaddrinfo, <netdb.h>); res_query and res_search
 * answer "no record" (-1, h_errno NO_DATA), so records like SRV and MX are
 * not looked up. dn_expand and dn_skipname read a DNS answer as RFC 1035
 * says. */
#pragma once
#include <arpa/nameser.h>
#include <netdb.h>
#include <netinet/in.h>

#ifdef __cplusplus
extern "C" {
#endif

int res_init(void);
int res_query(const char *name, int cls, int type, unsigned char *answer, int anslen);
int res_search(const char *name, int cls, int type, unsigned char *answer, int anslen);
int dn_expand(const unsigned char *msg, const unsigned char *eom, const unsigned char *src, char *dst, int dstsiz);
int dn_skipname(const unsigned char *src, const unsigned char *eom);

#ifdef __cplusplus
}
#endif
