#pragma once
#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

typedef uint64_t peos_cap_mask_t;

#define PEOS_CAP_FS_READ    (1ull << 0)
#define PEOS_CAP_FS_WRITE   (1ull << 1)
#define PEOS_CAP_PROCESS    (1ull << 2)
#define PEOS_CAP_DISPLAY    (1ull << 3)
#define PEOS_CAP_INPUT      (1ull << 4)
#define PEOS_CAP_AUDIO      (1ull << 5)
#define PEOS_CAP_NETWORK    (1ull << 6)
#define PEOS_CAP_MOUNT      (1ull << 7)
#define PEOS_CAP_POWER      (1ull << 8)
#define PEOS_CAP_DEBUG      (1ull << 9)
#define PEOS_CAP_SHM        (1ull << 10)
#define PEOS_CAP_INSTALL    (1ull << 11)
#define PEOS_CAP_MANAGE     (1ull << 12)
#define PEOS_CAP_NIC        (1ull << 13)   /* raw frames from the network card (netd only) */
#define PEOS_CAP_SERVICE    (1ull << 14)   /* register a name in the service registry */
#define PEOS_CAP_GPU        (1ull << 15)   /* the GPU: buffers, address spaces, work (peos/gpu.h) */
#define PEOS_CAP_TIME       (1ull << 16)   /* set the system's clock (timed, Settings) */
#define PEOS_CAP_JIT        (1ull << 17)   /* writes code and runs it: pages RW, then RX (never both) */
#define PEOS_CAP_FILEOP     (1ull << 18)   /* ask fileopd to copy, move, delete (no system call: fileopd checks it) */
#define PEOS_CAP_MICROPHONE (1ull << 19)   /* record from a microphone (peos/mic.h) */
#define PEOS_CAP_NET_LISTEN (1ull << 20)   /* accept TCP connections (net_tcp_listen; no system call: netd checks it) */
#define PEOS_CAP_GAMEPAD    (1ull << 21)   /* game controllers: buttons and vibration (peos/gamepad.h) */
#define PEOS_CAP_BLUETOOTH  (1ull << 22)   /* Bluetooth adapters: raw HCI packets (peos/bluetooth.h; bluetoothd only) */
#define PEOS_CAP_BT_DEVICES (1ull << 23)   /* bluetoothd's devices: search, pair, forget, the radio (the service "bluetooth") */
#define PEOS_CAP_SCREEN_CAPTURE (1ull << 24) /* read the screen and other windows (Starlight checks it: HOST CAPTURE_*) */
#define PEOS_CAP_CAMERA     (1ull << 25)   /* the cameras: their frames (peos/camera.h) */
#define PEOS_CAP_DISKS_ADMIN (1ull << 26)  /* change disks: tables, partitions, formatting (peos/disks.h) */
#define PEOS_CAP_AUDIO_CAPTURE (1ull << 27) /* record what the computer plays (peos_audio_capture_open) */
#define PEOS_CAP_NETWORK_ADMIN (1ull << 28) /* change the network, for everybody: address, DNS, the computer's name, joining,
                                             * forgetting, turning off the Wi-Fi ("network" alone: use it) */
#define PEOS_CAP_ALL        ((1ull << 29) - 1ull)

/* target_pid == 0 addresses the calling task. */
int64_t peos_cap_query(uint64_t target_pid, peos_cap_mask_t *out_caps);
int64_t peos_cap_grant(uint64_t target_pid, peos_cap_mask_t mask);
int64_t peos_cap_revoke(uint64_t target_pid, peos_cap_mask_t mask);

/* Limits the rights of the next peos_spawnv() child to (own rights & mask).
 * One-shot: it is consumed by that spawn, whether it succeeds or not. */
int64_t peos_cap_set_spawn_mask(peos_cap_mask_t mask);
#ifdef __cplusplus
}
#endif
