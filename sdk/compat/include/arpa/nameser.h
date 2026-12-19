/* <arpa/nameser.h>: the DNS message constants (RFC 1035 and the record
 * types after it), for the ports that read DNS answers (GLib's GIO,
 * 1.0.0 phase 13). PeOS resolves names through netd (getaddrinfo); the
 * queries of <resolv.h> answer "no record". */
#pragma once
#include <stdint.h>

#define NS_PACKETSZ 512
#define NS_MAXDNAME 1025
#define NS_MAXCDNAME 255
#define NS_MAXLABEL 63
#define NS_HFIXEDSZ 12
#define NS_QFIXEDSZ 4
#define NS_RRFIXEDSZ 10
#define NS_INT32SZ 4
#define NS_INT16SZ 2
#define NS_CMPRSFLGS 0xc0

#define PACKETSZ NS_PACKETSZ
#define MAXDNAME NS_MAXDNAME
#define MAXCDNAME NS_MAXCDNAME
#define MAXLABEL NS_MAXLABEL
#define HFIXEDSZ NS_HFIXEDSZ
#define QFIXEDSZ NS_QFIXEDSZ
#define RRFIXEDSZ NS_RRFIXEDSZ
#define INT32SZ NS_INT32SZ
#define INT16SZ NS_INT16SZ

typedef enum __ns_class {
    ns_c_invalid = 0, ns_c_in = 1, ns_c_2 = 2, ns_c_chaos = 3, ns_c_hs = 4,
    ns_c_none = 254, ns_c_any = 255, ns_c_max = 65536
} ns_class;

typedef enum __ns_type {
    ns_t_invalid = 0, ns_t_a = 1, ns_t_ns = 2, ns_t_md = 3, ns_t_mf = 4, ns_t_cname = 5, ns_t_soa = 6,
    ns_t_mb = 7, ns_t_mg = 8, ns_t_mr = 9, ns_t_null = 10, ns_t_wks = 11, ns_t_ptr = 12, ns_t_hinfo = 13,
    ns_t_minfo = 14, ns_t_mx = 15, ns_t_txt = 16, ns_t_rp = 17, ns_t_afsdb = 18, ns_t_x25 = 19,
    ns_t_isdn = 20, ns_t_rt = 21, ns_t_nsap = 22, ns_t_nsap_ptr = 23, ns_t_sig = 24, ns_t_key = 25,
    ns_t_px = 26, ns_t_gpos = 27, ns_t_aaaa = 28, ns_t_loc = 29, ns_t_nxt = 30, ns_t_eid = 31,
    ns_t_nimloc = 32, ns_t_srv = 33, ns_t_atma = 34, ns_t_naptr = 35, ns_t_kx = 36, ns_t_cert = 37,
    ns_t_a6 = 38, ns_t_dname = 39, ns_t_sink = 40, ns_t_opt = 41, ns_t_apl = 42, ns_t_tkey = 249,
    ns_t_tsig = 250, ns_t_ixfr = 251, ns_t_axfr = 252, ns_t_mailb = 253, ns_t_maila = 254,
    ns_t_any = 255, ns_t_zxfr = 256, ns_t_max = 65536
} ns_type;

#define C_IN ns_c_in
#define C_CHAOS ns_c_chaos
#define C_ANY ns_c_any
#define T_A ns_t_a
#define T_NS ns_t_ns
#define T_CNAME ns_t_cname
#define T_SOA ns_t_soa
#define T_PTR ns_t_ptr
#define T_MX ns_t_mx
#define T_TXT ns_t_txt
#define T_AAAA ns_t_aaaa
#define T_SRV ns_t_srv
#define T_NAPTR ns_t_naptr
#define T_ANY ns_t_any

/* 16 and 32 bits in network order out of an answer, the pointer moved on */
#define NS_GET16(s, cp) do { const unsigned char *t_cp = (const unsigned char *)(cp); \
    (s) = (uint16_t)(((uint16_t)t_cp[0] << 8) | t_cp[1]); (cp) += NS_INT16SZ; } while (0)
#define NS_GET32(l, cp) do { const unsigned char *t_cp = (const unsigned char *)(cp); \
    (l) = ((uint32_t)t_cp[0] << 24) | ((uint32_t)t_cp[1] << 16) | ((uint32_t)t_cp[2] << 8) | t_cp[3]; \
    (cp) += NS_INT32SZ; } while (0)
/* The header of a DNS message (RFC 1035, 4.1.1), as BIND's HEADER on a
 * little-endian machine */
typedef struct {
    unsigned id : 16;
    unsigned rd : 1, tc : 1, aa : 1, opcode : 4, qr : 1;
    unsigned rcode : 4, cd : 1, ad : 1, unused : 1, ra : 1;
    unsigned qdcount : 16;
    unsigned ancount : 16;
    unsigned nscount : 16;
    unsigned arcount : 16;
} HEADER;

#define GETSHORT NS_GET16
#define GETLONG NS_GET32
