#pragma once

#include <stdint.h>

/* Event model ABI (Milestone 2): rights on file descriptors, waiting on sets
 * of descriptors, timer and process descriptors, explicit inheritance.
 * Shared by the kernel (kernel/abi/event_abi.h) and userland. */

/* Rights of one descriptor. They can only be removed (peos_fd_restrict) and a
 * descriptor handed to a child never has more rights than the parent's. */
#define PEOS_FD_RD        0x01u   /* read */
#define PEOS_FD_WR        0x02u   /* write; for timers: arm/disarm */
#define PEOS_FD_WAIT      0x04u   /* wait for it to become ready */
#define PEOS_FD_MAP       0x08u   /* map it (shared memory, later phase) */
#define PEOS_FD_TRANSFER  0x10u   /* send it to another process (later phase) */
#define PEOS_FD_RIGHTS_ALL 0x1Fu

/* What a descriptor is (peos_fd_info): its kind, its rights, a file's size
 * (a pipe's: the bytes waiting in it), and for a pipe whether its other end
 * is still open. */
#define PEOS_FD_KIND_FILE    0u   /* a file on a disk or in the live root */
#define PEOS_FD_KIND_TTY     1u   /* the console */
#define PEOS_FD_KIND_PIPE    2u
#define PEOS_FD_KIND_DEVICE  3u   /* /dev/null, /dev/zero */
#define PEOS_FD_KIND_CHANNEL 4u
#define PEOS_FD_KIND_EVENT   5u   /* a timer or a process */
#define PEOS_FD_KIND_SHM     6u
#define PEOS_FD_KIND_OTHER   7u   /* input, audio, GPU, camera, Bluetooth... */

#define PEOS_FD_INFO_PIPE_READ   0x1u   /* the read end of a pipe */
#define PEOS_FD_INFO_PIPE_WRITE  0x2u   /* the write end */
#define PEOS_FD_INFO_PEER_GONE   0x4u   /* the other end of the pipe is closed */
#define PEOS_FD_INFO_TERMINAL    0x8u   /* a terminal's pipe: a person types at its other end */

/* peos_pipe_ex's flags. PEOS_PIPE_TERMINAL: the pipe carries what a person
 * types (the Terminal's keys to a program), so a program reading it talks
 * with that person (a prompt, a line at a time): isatty() says yes. */
#define PEOS_PIPE_TERMINAL       0x1u

typedef struct {
    uint32_t kind;     /* PEOS_FD_KIND_* */
    uint32_t rights;   /* PEOS_FD_* */
    uint64_t size;
    uint32_t flags;    /* PEOS_FD_INFO_* */
    uint32_t reserved; /* 0 */
} peos_fd_info_t;

/* What to wait for, and what was ready. */
#define PEOS_WAIT_READ   0x1u     /* data to read, end of stream, timer expired, process exited */
#define PEOS_WAIT_WRITE  0x2u     /* space to write, or the reader went away */
#define PEOS_WAIT_ERROR  0x8u     /* revents only: the descriptor cannot be waited on */

/* Descriptors in one wait at most. 1024 since 2026-12-19 (it was 64): a
 * port's poll() goes through one wait, and GLib's main loop in WebKit's
 * network process waits on every connection of a page (YouTube's are more
 * than 64). A program built with 64 still works: it passes fewer. */
#define PEOS_WAIT_MAX_ITEMS 1024u
#define PEOS_WAIT_FOREVER   (~0ull)

typedef struct {
    int32_t fd;
    uint16_t events;     /* requested PEOS_WAIT_* */
    uint16_t revents;    /* filled by the kernel */
} peos_wait_item_t;

/* Waiting on a word of memory, beside the descriptors (the threads of one
 * process: mutexes, condition variables, joins). The item is ready when the
 * 32-bit word at addr is not `expect` when wait looks, or when a thread of
 * the same process calls wake(addr, n) on it while waiting; a wake can come
 * with the word unchanged, so look at it again. addr must be 4-aligned.
 * wait's count with PEOS_WAIT_ADDRS set says that the address items follow
 * (the 4th and 5th arguments): peos_wait_addrs in libpeos. */
#define PEOS_WAIT_ADDRS     0x80000000u
#define PEOS_WAIT_MAX_ADDRS 16u
typedef struct {
    uint64_t addr;
    uint32_t expect;
    uint32_t revents;    /* filled by the kernel: PEOS_WAIT_READ when ready */
} peos_wait_addr_t;

/* One descriptor to hand to the next spawned child, besides 0/1/2. */
#define PEOS_SPAWN_MAX_FDS 32u
typedef struct {
    int32_t parent_fd;
    int32_t child_fd;    /* must be >= 3: 0/1/2 are passed as spawn arguments */
    uint32_t rights;     /* rights for the child, a subset of the parent's */
} peos_spawn_fd_t;

/* A program started with everything said at once (peos_spawn,
 * docs/peos_native_toolchain_plan.md section 16, the user's choice of
 * 2026-12-14): its path, its argv and environment exactly (argc strings then
 * envc strings, each ending in its NUL, one block of at most
 * PEOS_SPAWN_ARGS_MAX bytes; none: the path as argv[0], no environment), its
 * 0/1/2 (-1: none) and up to PEOS_SPAWN_MAX_FDS more descriptors. The
 * capability ceiling and the path scope of the one-shot calls before it
 * (spawn_set_caps, spawn_set_paths) apply as to spawnv. */
/* flags. PEOS_SPAWN_FAMILY: the child heads a family. Every program it starts,
 * and every one those start, is in it for good, whoever outlives whom; when the
 * head ends, in any way, they all end. So one peos_proc_end stops a command
 * with all it left behind. */
#define PEOS_SPAWN_FAMILY 0x1u
#define PEOS_SPAWN_ARGS_MAX  (256u * 1024u)
#define PEOS_SPAWN_ARGV_MAX  8192u   /* argc + envc */
typedef struct {
    uint64_t path;       /* the program */
    uint32_t path_len;   /* 1..PEOS_PATH_MAX - 1 (peos/fs_abi.h) */
    uint32_t flags;      /* PEOS_SPAWN_* or 0 */
    uint64_t args;       /* argc + envc strings, or 0 */
    uint32_t args_len;
    uint32_t argc;
    uint32_t envc;
    uint32_t fd_count;   /* fds[]: child_fd >= 3 */
    uint64_t fds;        /* peos_spawn_fd_t[fd_count], or 0 */
    int32_t stdin_fd, stdout_fd, stderr_fd;   /* the caller's, or -1 */
    uint32_t reserved;   /* 0 */
    /* Since 2026-12-15 (a request of the old size has none): the child's
     * working folder, resolved as the caller's paths are and within its
     * scope; 0: the caller's. The program's path is the caller's, as given. */
    uint64_t cwd;
    uint32_t cwd_len;    /* 0..PEOS_PATH_MAX - 1 */
    uint32_t reserved2;  /* 0 */
} peos_spawn_t;
#define PEOS_SPAWN_SIZE_V1 64u   /* the request before cwd */

/* Channels: a pair of connected descriptors carrying bounded messages of up to
 * PEOS_CHANNEL_MSG_MAX bytes and up to PEOS_CHANNEL_FDS_MAX descriptors. A
 * descriptor can be attached only if the sender holds PEOS_FD_TRANSFER on it;
 * the receiver gets the rights written in the message, never more than the
 * sender had. The sender keeps its own copy. */
/* 2048: a whole UDP datagram with its header, or a good piece of a TCP
 * stream, fits in one message (netd, milestone 4). */
#define PEOS_CHANNEL_MSG_MAX 2048u
#define PEOS_CHANNEL_FDS_MAX 4u
#define PEOS_CHANNEL_NONBLOCK 0x1u

/* Returned (as int64) by send/recv besides a byte count / 0 / -1. */
#define PEOS_CHANNEL_AGAIN  (-2)   /* nonblocking and the queue is full / empty */
#define PEOS_CHANNEL_CLOSED (-3)   /* the other end is closed (and, for recv, nothing is left) */

typedef struct {
    int32_t fd;          /* send: descriptor to attach. recv: the new descriptor */
    uint32_t rights;     /* send: rights to give. recv: rights it came with */
} peos_channel_fd_t;

typedef struct {
    void *data;          /* send: bytes to send. recv: buffer (>= PEOS_CHANNEL_MSG_MAX is always enough) */
    uint32_t len;        /* send: length. recv: in = capacity, out = bytes received */
    uint32_t nfds;       /* send: attached count. recv: out */
    peos_channel_fd_t fds[PEOS_CHANNEL_FDS_MAX];
} peos_channel_msg_t;

/* Input endpoint (peos_input_open): read() returns whole records. Events go
 * only to the most recently opened endpoint that is still open, so a program
 * in the background cannot read the keyboard. Consecutive unread mouse
 * motions are merged into one record. */
#define PEOS_INPUT_KEY   1u
#define PEOS_INPUT_MOUSE 2u

/* Mouse record codes. A tablet (VirtualBox, VMware, UTM, QEMU's usb-tablet)
 * knows where the pointer is, not how far it went: its records carry the
 * position, so the cursor stays under the host's even when motion was lost. */
#define PEOS_INPUT_MOUSE_RELATIVE 0u   /* dx, dy: motion */
#define PEOS_INPUT_MOUSE_ABSOLUTE 1u   /* dx, dy: position in screen pixels */

typedef struct {
    uint16_t type;       /* PEOS_INPUT_KEY or PEOS_INPUT_MOUSE */
    uint16_t code;       /* key: keycode, same codes as peos_input_event_t;
                            mouse: PEOS_INPUT_MOUSE_RELATIVE or _ABSOLUTE */
    uint8_t pressed;     /* key: 1 down, 0 up */
    uint8_t buttons;     /* mouse: buttons held after this event */
    int8_t wheel_x;      /* mouse */
    int8_t wheel_y;
    int32_t dx;          /* mouse: motion, or position (see code) */
    int32_t dy;
    uint64_t time_ns;    /* when the driver saw it (same clock as peos_input_event_t) */
} peos_input_record_t;

/* UDP datagrams on a netd connection (peos/net.h): every message is one
 * datagram, prefixed by this header (destination when sending, source when
 * receiving). */
typedef struct {
    uint8_t ip[4];
    uint16_t port;
    uint16_t len;        /* payload bytes after the header (set on read) */
} peos_udp_hdr_t;

/* Network card (peos_nic_open, needs the "nic" capability): every read is one
 * whole Ethernet frame (destination MAC first, no FCS), every write sends one.
 * Exclusive: while the descriptor is open, the kernel's own network stack
 * receives nothing. Wait for READ like any descriptor. It is also readable
 * when the link may have changed (Wi-Fi: joined, dropped), with no frame to
 * read, until peos_nic_info is called (0.16.0). */
#define PEOS_NIC_FRAME_MAX 1536u

typedef struct {
    uint8_t mac[6];
    uint8_t link_up;     /* 1 when the cable (or Wi-Fi association) is up */
    uint8_t media;       /* 1 Ethernet, 2 Wi-Fi, 0 unknown */
    uint16_t mtu;        /* largest IP packet: 1500 */
    uint16_t reserved;
    char name[16];       /* driver name, NUL-terminated */
} peos_nic_info_t;

/* Services (peos_svc_register / peos_svc_connect): a name book of channels.
 * The service registers a name and gets a listening descriptor. Every
 * connect creates a new channel: the client gets one end, and the service
 * receives the other on its listening descriptor, as a message carrying a
 * peos_svc_connect_t and one descriptor. When the service exits the name is
 * free again and its clients see their channels closed. Names: 1-31 of
 * a-z 0-9 . _ - */
#define PEOS_SVC_NAME_MAX 32u
#define PEOS_SVC_CONNECT_MAGIC 0x31435653u   /* "SVC1" */

typedef struct {
    uint32_t magic;          /* PEOS_SVC_CONNECT_MAGIC */
    uint32_t client_pid;
    uint64_t client_caps;    /* the client's capabilities when it connected */
} peos_svc_connect_t;
