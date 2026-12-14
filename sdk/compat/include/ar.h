/* libpeos-compat: the common archive format (ar, the static libraries),
 * for programs that read archives (GNU make's lib(member) targets). */
#pragma once

#define ARMAG "!<arch>\n"
#define SARMAG 8
#define ARFMAG "`\n"

struct ar_hdr {
    char ar_name[16];   /* "name/", or "/N" into the long names */
    char ar_date[12];
    char ar_uid[6];
    char ar_gid[6];
    char ar_mode[8];
    char ar_size[10];
    char ar_fmag[2];    /* ARFMAG */
};
