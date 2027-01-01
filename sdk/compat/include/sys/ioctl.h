/* libpeos-compat: ioctl. PeOS has no ioctl (native calls instead): it
 * fails with ENOTTY, except FIONBIO on a socket (its O_NONBLOCK, as fcntl).
 * FIONREAD: the bytes waiting in a pipe, or in a socket (up to 64 KB). */
#pragma once
#include <sys/ioccom.h>

#define FIONBIO _IOW('f', 126, int)
#define FIONREAD _IOR('f', 127, int)
/* A terminal's size: no ioctl answers it on PeOS (ENOTTY), the type is for
 * code that asks. */
struct winsize {
    unsigned short ws_row, ws_col, ws_xpixel, ws_ypixel;
};
#define TIOCGWINSZ 0x5413
#define TIOCSWINSZ 0x5414
#define TIOCSCTTY 0x540E
#define TIOCNOTTY 0x5422

#ifdef __cplusplus
extern "C" {
#endif
int ioctl(int fd, unsigned long request, ...);
#ifdef __cplusplus
}
#endif
