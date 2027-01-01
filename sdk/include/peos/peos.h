#pragma once
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>
#include <stddef.h>
#include "peos/alloc.h"
#include "peos/wifi.h"
#include "peos/capability.h"
#include "peos/metrics_abi.h"
#include "peos/sysinfo_abi.h"
#include "peos/power.h"
#include "peos/proc_abi.h"
#include "peos/path_scope_abi.h"
#include "peos/fs_abi.h"
#include "peos/event_abi.h"
#include "peos/disks.h"
#include "peos/gpu.h"
#include "peos/display.h"
#include "peos/audio_info.h"
#include "peos/mic.h"
#include "peos/camera.h"

typedef struct {
    uint32_t width;
    uint32_t height;
    uint32_t pitch;
    uint16_t bpp;
    uint8_t rshift, gshift, bshift;
    uint8_t rsize, gsize, bsize;
} peos_fb_info_t;

typedef struct {
    uint64_t addr;
    uint64_t len;
} peos_fb_map_t;

typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t width;
    uint32_t height;
} peos_fb_rect_t;

typedef struct {
    uint64_t addr;
    uint64_t len;
} peos_shm_map_t;

typedef struct {
    uint8_t ip[4];
    uint8_t netmask[4];
    uint8_t gateway[4];
    uint8_t dns[4];
    uint8_t mac[6];        // filled by netcfg_get (all zero when there is no NIC)
    uint8_t reserved[2];
} peos_netcfg_t;

typedef struct {
    char name[32];
    uint8_t type;
    uint8_t reserved[3];
    uint32_t sector_size;
    uint64_t sector_count;
} peos_install_disk_t;

// Where PeOS can be installed on a disk (release 0.17.0, phase 4): the whole
// disk, a free space of its GPT, or one of its partitions put in place.
enum {
    PEOS_INSTALL_PLACE_DISK = 0,        // the whole disk: everything on it goes
    PEOS_INSTALL_PLACE_FREE = 1,        // a free space: nothing else is touched
    PEOS_INSTALL_PLACE_PARTITION = 2,   // a partition, erased and replaced
};
enum {
    PEOS_INSTALL_WHY_OK = 0,
    PEOS_INSTALL_WHY_SMALL = 1,         // under 8 GiB, or the system does not fit
    PEOS_INSTALL_WHY_PROTECTED = 2,     // macOS (APFS, Recovery), an EFI partition, Windows's reserved/recovery
    PEOS_INSTALL_WHY_IN_USE = 3,        // mounted, or the system started from it
    PEOS_INSTALL_WHY_READ_ONLY = 4,     // the disk is not writable
};
typedef struct {
    char target[32];        // what peos_install_run takes: "nvme0n1", "nvme0n1p3", "nvme0n1@2048"
    uint8_t kind;           // PEOS_INSTALL_PLACE_*
    uint8_t part_type;      // a partition's PEOS_PART_* (peos/disks.h)
    uint8_t usable;         // 1 when the installer may use it
    uint8_t why;            // PEOS_INSTALL_WHY_* when not
    uint32_t sector_size;
    uint64_t first_lba;     // where it starts and how long it is, in the disk's sectors
    uint64_t lba_count;
} peos_install_place_t;

typedef struct {
    uint32_t status;
    uint32_t phase;
    uint32_t percent;
    int32_t result;
    uint64_t bytes_done;
    uint64_t bytes_total;
    char target[32];
    char message[64];
} peos_install_progress_t;

typedef struct {
    uint64_t size;
    uint64_t mtime_ns;
    uint64_t ctime_ns;
    uint8_t is_dir;
    uint8_t kind;      // PEOS_STAT_FILE, DIR, LINK (stat_ex NOFOLLOW only), CHAR (peos/fs_abi.h)
    uint8_t _pad[6];
} peos_stat_t;

typedef struct {
    const char *buf;
    size_t len;
    size_t pos;
} peos_dir_iter_t;

#ifndef PEOS_INPUT_EVENT_T_DEFINED
#define PEOS_INPUT_EVENT_T_DEFINED 1
typedef struct peos_input_event {
    uint16_t code;      // keycode interno
    uint8_t pressed;    // 1=down, 0=up
    uint8_t reserved;
    uint64_t time_ns;
} peos_input_event_t;
#endif

#ifndef PEOS_MOUSE_EVENT_T_DEFINED
#define PEOS_MOUSE_EVENT_T_DEFINED 1
typedef struct peos_mouse_event {
    int32_t dx;
    int32_t dy;
    uint8_t buttons;
    int8_t wheel_y;
    int8_t wheel_x;
    uint8_t reserved;
    uint64_t time_ns;
} peos_mouse_event_t;
#endif

static inline uint64_t align_up(uint64_t v, uint64_t a) { return (v + a - 1) & ~(a - 1); }

int atoi(const char *s);
// Minimal userland API built on top of PeOS syscalls.

uint64_t peos_write(const void *buf, size_t len);
uint64_t peos_write_fd(uint64_t fd, const void *buf, size_t len);
uint64_t peos_puts(const char *s);
uint64_t peos_read(void *buf, size_t len);
uint64_t peos_read_fd(uint64_t fd, void *buf, size_t len);
void peos_clear(void);
uint64_t peos_exec(const char *path, size_t len);
uint64_t peos_execv(const char *path, size_t len, const char *arg_str);
uint64_t peos_getpid(void);
/* Fills *out with kernel counters and latency histograms (needs PEOS_CAP_DEBUG). */
int64_t peos_metrics(peos_metrics_t *out);
// CPU time counters, volume, uptime, memory and disk, for any task (SYS_SYSINFO).
int64_t peos_sysinfo(peos_sysinfo_t *out);
// The processes running (SYS_PROC_LIST): count written to out, or -1.
int64_t peos_proc_list(peos_proc_info_t *out, size_t max);
// End a process (SYS_PROC_KILL, needs PEOS_CAP_MANAGE): 0 or -1.
int64_t peos_proc_kill(uint64_t pid);
/* The memory a process holds (pid from peos_proc_list): the bytes of RAM its
 * address space maps, shared ones (a window's pixels) included; -1 when it
 * is gone. */
int64_t peos_proc_memory(uint64_t pid);
/* The CPU time (ns) a thread of this process has run (tid from
 * peos_thread_spawn; 0: the calling thread), or -1 (no such thread here). */
int64_t peos_thread_cpu_ns(uint64_t tid);
/* The same for the whole process: all its threads, the ended ones too. */
int64_t peos_proc_cpu_ns(void);
/* Another thread of this process (tid from peos_thread_spawn) stopped where
 * its registers are saved, waiting until it is; suspensions add up, and it
 * goes on when each is undone. Its user registers while it is stopped
 * (peos/proc_abi.h). 0 or -1 (not another thread of this process, or not
 * suspended). JavaScriptCore's garbage collector. */
int64_t peos_thread_suspend(uint64_t tid);
int64_t peos_thread_resume(uint64_t tid);
int64_t peos_thread_regs(uint64_t tid, peos_thread_regs_t *out);
// The kernel watchdog (SYS_WATCHDOG, needs PEOS_CAP_DEBUG): a CPU stuck for
// 5 s says where on the screen. Off by default. 1 on, 0 off, or -1.
#define PEOS_WATCHDOG_STATUS 0
#define PEOS_WATCHDOG_ON 1
#define PEOS_WATCHDOG_OFF 2
int64_t peos_watchdog(int op);
// An ACPI table of the firmware, by index (SYS_ACPI_TABLE, needs
// PEOS_CAP_DEBUG): the table's whole length (copies what fits in len), or -1
// past the last one. The tables of the XSDT, then the DSDT.
int64_t peos_acpi_table(uint32_t index, void *buf, size_t len);
/* The GPU (peos/gpu.h): descriptors, or -1; 0/-1 for info, map and bind. */
int64_t peos_gpu_open(void);
int64_t peos_gpu_info(int64_t gpu, peos_gpu_info_t *out);
int64_t peos_gpu_vm_create(int64_t gpu);
/* A buffer's number in gpu (from 1), or 0. */
uint32_t peos_gpu_bo_create(int64_t gpu, uint64_t size, uint32_t flags);
int64_t peos_gpu_bo_map(int64_t gpu, uint32_t bo, peos_gpu_map_t *out);
int64_t peos_gpu_bo_close(int64_t gpu, uint32_t bo);
int64_t peos_gpu_vm_bind(int64_t vm, const peos_gpu_bind_t *ops, uint32_t count);
int64_t peos_gpu_queue_create(int64_t vm, uint32_t engine);
int64_t peos_gpu_exec(int64_t queue, const peos_gpu_exec_t *exec);
/* virgl (info.kind PEOS_GPU_KIND_VIRTIO): a 3D resource's number, or 0; a
 * copy to or from the host, 0/-1; a capset into buf, its size or -1. */
uint32_t peos_gpu_res_create(int64_t gpu, const peos_gpu_res_t *res);
int64_t peos_gpu_transfer(int64_t gpu, const peos_gpu_transfer_t *t);
int64_t peos_gpu_capset(int64_t gpu, uint32_t id, uint32_t version, void *buf, uint32_t len);
/* virgl: a command stream (len bytes, a multiple of 4) run in gpu's
 * context: a "done" descriptor, or -1. */
int64_t peos_gpu_submit(int64_t gpu, const void *cmd, uint32_t len);
// Cryptographic random bytes from the kernel (SYS_RANDOM, any task): len or -1.
int64_t peos_random(void *buf, size_t len);
/* Path scope: narrow what this task (and its children) may touch. Never widens. */
int64_t peos_path_scope_set(const peos_path_grant_t *grants, size_t count);
/* Path scope for the next peos_spawnv() child: (own scope narrowed by grants). One-shot. */
int64_t peos_path_set_spawn_scope(const peos_path_grant_t *grants, size_t count);
// One folder (or file) more for a program the caller started, which already
// has a scope: what the user chose for it in Starlight's window (1.0.0 plan,
// phase 21, question 16). Needs "manage", and never gives more than the
// caller has, the whole disk, or a private place (kernel/security/path_scope.c).
// 0, or -1 (also when the program has no room for one more).
int64_t peos_path_scope_add(uint64_t pid, const peos_path_grant_t *grant);
int64_t peos_path_scope_query(peos_path_scope_t *out);
/* Event model. Every descriptor has rights (PEOS_FD_*) that can only shrink. */
int64_t peos_fd_restrict(uint64_t fd, uint32_t keep_rights);
int64_t peos_fd_rights(uint64_t fd);
/* What one of the caller's descriptors is (peos/event_abi.h): its kind, its
 * rights, a file's size, whether a pipe's other end is gone. 0 or -1. */
int64_t peos_fd_info(uint64_t fd, peos_fd_info_t *out);
/* The open file made size bytes long: shorter (what was past it is gone) or
 * longer (zeros). The descriptor must be open for writing. 0 or PEOS_FS_*
 * (peos/fs_abi.h): PEOS_FS_ENOTSUP when it is not a file on a disk. */
int64_t peos_ftruncate(uint64_t fd, uint64_t size);
/* Some bytes of an open file locked, tested or given back (peos/fs_abi.h):
 * 0 or PEOS_FS_*, PEOS_FS_EBUSY when another program's lock is in the way. */
int64_t peos_file_lock(uint64_t fd, peos_file_lock_t *lock);
/* A second descriptor of the same object, with the same rights. */
int64_t peos_fd_dup(uint64_t fd);
/* target becomes a descriptor of fd's object, with fd's rights (its old one
 * is closed first): dup2. Returns target, or -1. */
int64_t peos_fd_dup_to(uint64_t fd, uint64_t target);
/* Spawned children get only 0/1/2; list extra descriptors for the next spawnv here. */
int64_t peos_spawn_set_fds(const peos_spawn_fd_t *fds, size_t count);
/* Start a program with its argv, environment and descriptors at once
 * (peos/event_abi.h, peos_spawn_t). Returns its pid, or -1. */
int64_t peos_spawn(const peos_spawn_t *req);
/* Wait until one item is ready or timeout_ns passes (PEOS_WAIT_FOREVER, 0 = poll).
 * Returns the number of ready items (their revents are set), 0 on timeout, -1 on error. */
int64_t peos_wait(peos_wait_item_t *items, size_t count, uint64_t timeout_ns);
/* Timer descriptor: read() returns a uint64_t count of expirations. */
int64_t peos_timer_create(void);
int64_t peos_timer_set(uint64_t fd, uint64_t initial_ns, uint64_t interval_ns);
/* Process descriptor for a direct child: readable when it exits; read() returns
 * its int32_t exit code and reaps it. */
int64_t peos_proc_open(uint64_t pid);
/* Ends the child of a process descriptor (peos_proc_open): the descriptor is
 * the right, so no "manage" capability, and no other process. 0, or -1 (not
 * a process descriptor of this process, or the child has already ended).
 * The descriptor then becomes readable with the child's end, as always. */
int64_t peos_proc_end(uint64_t fd);
/* Input endpoint: read() returns peos_input_record_t; wait on it with PEOS_WAIT_READ. */
int64_t peos_input_open(void);
/* Playback stream: write 48 kHz s16le stereo PCM. A write waits for room
 * (peos_fwrite_nb does not); wait with PEOS_WAIT_WRITE for space for a period. */
int64_t peos_audio_open(void);
/* The network card as a descriptor of whole Ethernet frames (needs "nic"):
 * read one frame per call into a PEOS_NIC_FRAME_MAX buffer, write one frame
 * per call. Exclusive: netd holds it. The network itself is peos/net.h. */
int64_t peos_nic_open(uint32_t index);
int64_t peos_nic_info(int64_t fd, peos_nic_info_t *out);
/* Service registry: register a name (needs "service") to get a listening
 * channel; connect to a name to get a channel to its service. */
int64_t peos_svc_register(const char *name);
int64_t peos_svc_connect(const char *name);
/* Channels (see event_abi.h). send/recv return 0 / byte count, PEOS_CHANNEL_AGAIN,
 * PEOS_CHANNEL_CLOSED or -1. */
int64_t peos_channel_create(int64_t out_pair[2]);
int64_t peos_channel_send(int64_t fd, const peos_channel_msg_t *msg, uint64_t flags);
int64_t peos_channel_recv(int64_t fd, peos_channel_msg_t *msg, uint64_t flags);
int64_t peos_thread_spawn(void (*entry)(void *), void *arg, void *stack_top);
uint64_t peos_waitpid(uint64_t pid, int *status);
uint64_t peos_waitpid_flags(uint64_t pid, int *status, uint64_t flags);
uint64_t peos_pipe(uint64_t out_pair[2]);
// A pipe with PEOS_PIPE_* flags (peos/event_abi.h): PEOS_PIPE_TERMINAL for
// the keys a person types to a program (the Terminal's).
uint64_t peos_pipe_ex(uint64_t out_pair[2], uint32_t flags);
int64_t peos_spawnv(const char *path, size_t len, const char *arg_str,
                    int64_t stdin_fd, int64_t stdout_fd, int64_t stderr_fd);
uint64_t peos_fopen(const char *path, size_t len, uint64_t flags);
uint64_t peos_fread(uint64_t fd, void *buf, size_t len);
uint64_t peos_fwrite(uint64_t fd, const void *buf, size_t len);
uint64_t peos_fread_nb(uint64_t fd, void *buf, size_t len);
uint64_t peos_fwrite_nb(uint64_t fd, const void *buf, size_t len);
uint64_t peos_fseek(uint64_t fd, size_t pos);
uint64_t peos_fsize(uint64_t fd);
uint64_t peos_fclose(uint64_t fd);
uint64_t peos_chdir(const char *path, size_t len);
uint64_t peos_getcwd(char *buf, size_t len);
/* The names in a folder, "name\n" (a folder "name/\n"); out_len at most
 * PEOS_READDIR_MAX (a larger one gets nothing). Filled to out_len - 1 or
 * more: there may be more names than fit. */
#define PEOS_READDIR_MAX 65536u
uint64_t peos_readdir(const char *path, size_t path_len, char *out, size_t out_len);
int64_t peos_readdir_begin(const char *path, size_t path_len,
                           char *buf, size_t buf_len, peos_dir_iter_t *it);
int64_t peos_readdir_next(peos_dir_iter_t *it, char *name, size_t name_len);
uint64_t peos_stat(const char *path, size_t path_len, peos_stat_t *out, size_t out_len);
// stat with an error that says why (PEOS_FS_*, peos/fs_abi.h), and
// PEOS_STAT_NOFOLLOW: a link itself (kind PEOS_STAT_LINK). 0 or negative.
int64_t peos_stat_ex(const char *path, size_t path_len, peos_stat_t *out, uint32_t flags);
// A symbolic link at path holding target (peos/fs_abi.h). 0 or PEOS_FS_*.
int64_t peos_symlink(const char *target, size_t target_len, const char *path, size_t path_len);
// The target of the link at path (not followed), into buf (no NUL): its
// whole length (copies what fits), or PEOS_FS_* (PEOS_FS_EINVAL: not a link).
int64_t peos_readlink(const char *path, size_t path_len, char *buf, size_t cap);
// When the file or folder at path was last written becomes mtime_ns
// (nanoseconds since 1970; peos/fs_abi.h). 0 or PEOS_FS_*.
int64_t peos_set_mtime(const char *path, size_t path_len, uint64_t mtime_ns);
/* What was written so far is on the disks, out of their own caches: it stays
 * even if the power goes now. 0, or -1 (fs.write). */
int64_t peos_disk_sync(void);
// The absolute path that path leads to, with no ".", ".." or links in it: 1,
// or 0 (nothing there, links that go round, no room). Two paths are the same
// file when it is the same for both (PeOS has no file numbers).
int peos_real_path(const char *path, char *out, size_t cap);
uint64_t peos_mkdir(const char *path, size_t len);
uint64_t peos_unlink(const char *path, size_t len);
uint64_t peos_rename(const char *oldpath, size_t old_len, const char *newpath, size_t new_len);
uint64_t peos_rmdir(const char *path, size_t len, uint64_t flags);
int64_t peos_exists(const char *path, size_t path_len);
int64_t peos_is_dir(const char *path, size_t path_len);
int64_t peos_is_file(const char *path, size_t path_len);
int64_t peos_mkdir_p(const char *path, size_t path_len);
int64_t peos_read_file(const char *path, size_t path_len, void *out, size_t out_cap, size_t *out_size);
int64_t peos_write_file(const char *path, size_t path_len, const void *data, size_t data_len, uint64_t open_flags);
int64_t peos_path_join(const char *base, const char *name, char *out, size_t out_len);
int64_t peos_path_basename(const char *path, char *out, size_t out_len);
int64_t peos_path_parent(const char *path, char *out, size_t out_len);
uint64_t peos_mount(const char *dev, size_t dev_len, const char *mount_path, size_t mount_len,
                    const char *fs_name, size_t fs_len);
uint64_t peos_umount(const char *mount_path, size_t mount_len);
uint64_t peos_mounts(char *out, size_t out_len);
void peos_sleep(uint64_t ticks);
__attribute__((noreturn)) void peos_exit(uint64_t code);
uint64_t peos_poweroff(void);
uint64_t peos_reboot(void);
uint64_t peos_time(void);
// The steady clock: unix nanoseconds from the boot's clock, never jumps (for
// deadlines and measures). The wall clock may move (the network's time, the
// user's): peos_time() and peos_time_wall_ns().
uint64_t peos_time_ns(void);
uint64_t peos_time_wall_ns(void);
// The time zone the user chose in Settings, by its IANA name ("Europe/Rome");
// "UTC" when it is not a known one. localtime() is already in it.
const char *peos_timezone(void);
// Sets the wall clock (unix nanoseconds, UTC) and the computer's clock. 0, or
// -1 (no "time" capability, or a time before 2020).
int64_t peos_time_set(uint64_t unix_ns);
// The screen's light in permille (PEOS_BACKLIGHT_MAX): -1 when PeOS does not
// drive it. peos_backlight_set needs "power".
int64_t peos_backlight_get(void);
int64_t peos_backlight_set(uint32_t permille);
// The battery: 0 and *out, or -1 (no battery PeOS can read).
int64_t peos_battery(peos_battery_t *out);
uint64_t peos_hwinfo(uint64_t *ram_total, uint64_t *ram_free,
                     uint64_t *disk_total, uint64_t *disk_free);
int64_t peos_hwinfo_report(char *buf, size_t len);
uint64_t peos_brk(uint64_t addr);
/* Anonymous private memory: the address, or -1. prot 0 (no access) reserves
 * the range without pages: touching it is a fault until peos_mprotect makes
 * parts of it usable, and those parts get their pages at the first touch
 * (PCSX2 plan, phase 1). PEOS_MAP_FIXED: exactly at addr, on free room or
 * over reservations and views (they go; the new memory is lazy there too),
 * never over memory mapped with access at once or other pages. */
uint64_t peos_mmap(uint64_t addr, uint64_t len, uint64_t prot, uint64_t flags);
uint64_t peos_munmap(uint64_t addr, uint64_t len);
/* Pages of this program's own memory (peos_mmap, peos_shm_view) become
 * PEOS_PROT_READ, READ|WRITE, READ|EXEC (the "jit" capability) or 0 (no
 * access: pages already touched keep their content, unreachable), never
 * WRITE and EXEC together. Views take 0, READ or READ|WRITE. 0; -1 refused
 * (rights, W^X, no "jit", too many zones, memory the kernel lent); or
 * PEOS_MPROTECT_NOT_MAPPED: some of the range is not mmap memory. */
#define PEOS_MPROTECT_NOT_MAPPED (-2)
int64_t peos_mprotect(uint64_t addr, uint64_t len, uint64_t prot);
// Pages of an anonymous mapping (SYS_MRELEASE): PEOS_MRELEASE_OUT gives their
// memory back but keeps the range reserved (touching it then is a fault);
// PEOS_MRELEASE_IN maps zeroed pages there again. 0 or -1.
#define PEOS_MRELEASE_OUT 0u
#define PEOS_MRELEASE_IN 1u
int64_t peos_mrelease(uint64_t addr, uint64_t len, uint32_t op);
int64_t peos_shm_create(size_t len);
int64_t peos_shm_map(uint64_t id, peos_shm_map_t *out);
int64_t peos_shm_destroy(uint64_t id);
/* Shared memory as a descriptor: freed when the last descriptor closes and it
 * was never mapped. Mapping is read-only when the descriptor lacks PEOS_FD_WR. */
int64_t peos_shm_create_fd(size_t len);
int64_t peos_shm_map_fd(int64_t fd, peos_shm_map_t *out);
/* Let `pid` and its descendants map an id-based object (creator only). */
int64_t peos_shm_allow(uint64_t id, uint64_t pid);
/* A view of the bytes [off, off+len) of a shared memory descriptor (off a
 * multiple of 4096) at addr: the address, or -1. PEOS_MAP_FIXED: exactly at
 * addr, over a reservation, anonymous memory or other views (gone); 0: addr
 * is a wish. prot 0 (no access until peos_mprotect), PEOS_PROT_READ or
 * READ|WRITE (a descriptor with PEOS_FD_WR), or READ|EXEC for a program
 * with "jit" (a JIT runs its code from such a view and writes it through a
 * READ|WRITE one: never both on one page; an executable view never becomes
 * writable). The same object may be seen at many places; its pages come at
 * the first touch. peos_munmap ends it. */
uint64_t peos_shm_view(int64_t fd, uint64_t off, uint64_t addr, uint64_t len, uint64_t prot, uint64_t flags);
/* The object becomes len bytes (0 too: up to 1 GiB) while nothing maps or
 * views it; new pages come at the first touch ("shm", PEOS_FD_WR). 0/-1. */
int64_t peos_shm_resize(int64_t fd, uint64_t len);
uint64_t peos_fbinfo(peos_fb_info_t *out);
uint64_t peos_fbpresent(const void *buf, size_t len, uint64_t flags);
int64_t peos_fbpresent_damage(const void *frame, size_t frame_len,
                              const peos_fb_rect_t *rects, size_t rect_count,
                              uint64_t flags);
int64_t peos_fbmap(peos_fb_map_t *out, uint64_t flags);
int64_t peos_fb_set_mode(uint32_t width, uint32_t height);
// The screen's modes: the one PeOS started in, the live driver's, the firmware's (peos/display.h).
int64_t peos_fb_modes(peos_fb_modes_t *out);
// The sound card: whether there is one, its name, its outputs, the volume (peos/audio_info.h).
int64_t peos_audio_info(peos_audio_info_t *out);
// The output (peos/audio_info.h): PEOS_AUDIO_OUT_SPEAKER, the speakers even
// with the headphones in (until they come out); 0, the headphones when they
// are in. 0, or -1 (no "audio" capability, no card that can choose).
int64_t peos_audio_set_output(uint32_t which);
// A capture stream (peos/mic.h; needs "microphone"): PEOS_MIC_DEFAULT,
// PEOS_MIC_USB or PEOS_MIC_BUILTIN -> a descriptor that reads 48 kHz S16
// stereo frames (peos_fread waits for 10 ms, peos_fread_nb does not), waited
// on with PEOS_WAIT_READ; or -1 (no right, no such microphone).
int64_t peos_mic_open(uint32_t which);
// What the computer plays (every program's sound mixed, before the volume:
// needs "audio.capture"): a descriptor read as a microphone's (48 kHz S16
// stereo frames, PEOS_WAIT_READ). Nothing comes while nothing plays: a
// recorder puts the silence itself, by the clock. -1: no right, no sound card.
int64_t peos_audio_capture_open(void);
// The game controllers (peos/gamepad.h; needs "gamepad"): a descriptor that
// reads whole peos_gamepad_record_t (the controllers there, then every
// change), takes peos_gamepad_cmd_t (vibration) and is waited on with
// PEOS_WAIT_READ. Only the newest open one gets records. -1: no right.
int64_t peos_gamepad_open(void);
// A Bluetooth adapter (peos/bluetooth.h; needs "bluetooth", bluetoothd's):
// index 0..PEOS_BT_MAX-1 -> a descriptor that reads and writes whole HCI
// packets in H4 form (type byte first), one opener at a time; index
// PEOS_BT_WATCH -> a descriptor that reads peos_bt_info_t records (the
// adapters there, then each one that comes or goes). Waited on with
// PEOS_WAIT_READ. -1: no right, no such adapter, already open.
int64_t peos_bt_open(uint32_t index);
// A virtual HID device (peos/hid.h; needs "bluetooth", bluetoothd's): the
// report descriptor of a device the kernel cannot reach (HID over GATT) ->
// a descriptor that takes its input reports (report ID first), reads the
// peos_hid_output_t reports for it (vibration) and is waited on with
// PEOS_WAIT_READ; closing it removes the device. -1: no right, nothing
// the kernel can use in the descriptor, no room.
struct peos_hid_create_info;
int64_t peos_hid_create(const struct peos_hid_create_info *info);
// The cameras (peos/camera.h): at most max written into out; how many
// there are, or -1. Needs no right.
int64_t peos_camera_list(peos_camera_info_t *out, uint32_t max);
/* Taking back a microphone or a camera given to another process: a leash on
 * the stream of fd (peos_mic_open, peos_audio_capture_open, peos_camera_open).
 * When the leash is closed, or this process ends, the stream ends for every
 * program that has it, however many copies there are: nothing more to read,
 * the camera off and free for others. It does not keep the stream open by
 * itself: PEOS_WAIT_READ on it says that the last copy is closed. It cannot be
 * sent to another process. -1: not such a descriptor, or already over. */
int64_t peos_capture_leash(int64_t fd);
// A camera opened with a format (needs "camera"): its id from the list, a
// fourcc, a size it gives, the frames a second wanted (0: its default; the
// nearest it allows) -> a descriptor waited on with PEOS_WAIT_READ (a new
// frame, or the end), closed with peos_close (the camera stops); or -1 (no
// right), PEOS_CAMERA_ERR_BUSY, _NONE, _MEMORY.
int64_t peos_camera_open(uint32_t id, uint32_t fourcc, uint32_t width, uint32_t height, uint32_t fps);
// The region of its frames (peos/camera.h), mapped; NULL on failure. It
// stays mapped after the close (peos_munmap(shm, len) gives it back; len
// from the second form).
peos_camera_shm_t *peos_camera_map(int64_t fd);
int64_t peos_camera_map_len(int64_t fd, peos_camera_shm_t **out, uint64_t *len);
// The newest frame not taken yet: 1 and *data, *bytes, *seq (it stays whole
// until the next take); 0 none new; -1 the stream ended (shm->ended says why).
int peos_camera_take(peos_camera_shm_t *shm, const uint8_t **data, uint32_t *bytes, uint32_t *seq);
// The microphones there, the one recording, the counts (peos/mic.h).
int64_t peos_mic_info(peos_mic_info_t *out);
// A descriptor readable (8 bytes, a change counter) when a sound device or
// microphone comes or goes, or a choice or the microphone's volume changes;
// readable at once the first time (peos/audio_info.h). -1: none.
int64_t peos_audio_watch(void);
// The output or the microphone to use (PEOS_AUDIO_CHOOSE_OUTPUT, _INPUT) by
// its name (peos_audio_info_t's controller or usb_name; peos_mic_info_t's
// usb_name or PEOS_MIC_BUILTIN_NAME); "" or NULL: automatic (the USB device
// when one is in). Kept until the next restart: Settings writes it in
// /system/config/audio.cfg (output=, input=). 0, or -1 (no "audio").
int64_t peos_audio_choose(uint32_t what, const char *name);
// How loud the microphones record, 0..100 (PEOS_MIC_VOLUME_UNITY: as they
// come). 0, or -1 (no "audio").
int64_t peos_mic_set_volume(uint32_t volume);
// Every output and microphone, by name (peos/audio_info.h): at most max
// written into out; how many there are, or -1.
int64_t peos_audio_devices(peos_audio_device_t *out, uint32_t max);
// /system/config/audio.cfg as the kernel has it now: the volume, the output
// and the microphone chosen by hand, the microphone's volume (the kernel
// reads it at boot). Whoever changes one of them calls it, so that none of
// the others is lost. 0, or -1 (not written: the live ISO).
int64_t peos_audio_save_config(void);
int64_t peos_cursor_set_visible(uint64_t visible);
int64_t peos_cursor_move_abs(uint32_t x, uint32_t y);
int64_t peos_cursor_set_image_rgba(const void *rgba, uint32_t width, uint32_t height,
                                   uint32_t hot_x, uint32_t hot_y);
int64_t peos_bootlog_snapshot(void *buf, size_t len);
uint64_t peos_input_mode(uint64_t mode);
uint64_t peos_input_poll(peos_input_event_t *out, size_t max_events);
int64_t peos_input_mouse(peos_mouse_event_t *out);
int peos_net_parse_ipv4(const char *s, uint8_t out[4]);
int peos_net_dns_resolve_a(const char *host, uint8_t out_ip[4], uint32_t timeout_ticks);
int peos_net_resolve_ipv4(const char *host_or_ip, uint8_t out_ip[4], uint32_t timeout_ticks);
int64_t peos_audio_set_log_level(uint32_t level);
int64_t peos_install_list_disks(peos_install_disk_t *out, size_t max_entries);
int64_t peos_install_get_progress(peos_install_progress_t *out);
/* The places of one disk ("nvme0n1"): the whole disk first, then in disk
 * order its partitions and free spaces (1 GiB or more). Count, or -1. */
int64_t peos_install_list_places(const char *disk, size_t len, peos_install_place_t *out, size_t max_entries);
/* target: a disk (all of it), a partition (put in place: "nvme0n1p3") or a
 * free space ("nvme0n1@<first LBA>"), as peos_install_list_places gives. */
int64_t peos_install_run(const char *target, size_t len);

size_t peos_strlen(const char *s);
void *peos_memset(void *dst, int c, size_t n);
void *peos_memcpy(void *dst, const void *src, size_t n);

// Open flags (userland)
#define PEOS_O_READ  0x0u
#define PEOS_O_CREAT 0x1u
#define PEOS_O_TRUNC 0x2u
#define PEOS_O_WRITE 0x4u
#define PEOS_O_NEW   0x8u  // with CREAT: only if the name is not there, not even as a link; of two at once, one makes it
#define PEOS_O_APPEND 0x10u // with WRITE: every write goes at the file's end as it is then, whoever else writes there
#define PEOS_FD_NONBLOCK_BIT (1ull << 63)

#define PEOS_RMDIR_RECURSIVE 0x1u

// mmap prot flags
#define PEOS_PROT_READ   (1u << 0)
#define PEOS_PROT_WRITE  (1u << 1)
#define PEOS_PROT_EXEC   (1u << 2)

// mmap map flags
#define PEOS_MAP_PRIVATE 0x02u
#define PEOS_MAP_FIXED   0x10u
#define PEOS_MAP_ANON    0x20u

// Input modes
#define PEOS_INPUT_MODE_COOKED 0u
#define PEOS_INPUT_MODE_RAW    1u

#define PEOS_WAIT_NOHANG 0x1u

#define PEOS_INSTALL_STATUS_IDLE 0u
#define PEOS_INSTALL_STATUS_BUSY 1u
#define PEOS_INSTALL_STATUS_DONE 2u
#define PEOS_INSTALL_STATUS_ERROR 3u

#define PEOS_INSTALL_PHASE_NONE 0u
#define PEOS_INSTALL_PHASE_PREPARE 1u
#define PEOS_INSTALL_PHASE_PARTITION 2u
#define PEOS_INSTALL_PHASE_WRITE_ESP 3u
#define PEOS_INSTALL_PHASE_WRITE_ROOT 4u
#define PEOS_INSTALL_PHASE_FINALIZE 5u

// fbpresent flags
#define PEOS_FBPRESENT_EXCLUSIVE (1u << 0)
#define PEOS_FBPRESENT_DAMAGE_MAX_RECTS 256u
// fbmap flags
#define PEOS_FBMAP_EXCLUSIVE     (1u << 0)

// Keycodes (PS/2 Set 1 style, extended keys use 0xE0xx).
#define PEOS_KEY_ESC    0x0001u
#define PEOS_KEY_Q      0x0010u
#define PEOS_KEY_W      0x0011u
#define PEOS_KEY_E      0x0012u
#define PEOS_KEY_R      0x0013u
#define PEOS_KEY_T      0x0014u
#define PEOS_KEY_Y      0x0015u
#define PEOS_KEY_U      0x0016u
#define PEOS_KEY_I      0x0017u
#define PEOS_KEY_O      0x0018u
#define PEOS_KEY_P      0x0019u
#define PEOS_KEY_A      0x001Eu
#define PEOS_KEY_S      0x001Fu
#define PEOS_KEY_D      0x0020u
#define PEOS_KEY_F      0x0021u
#define PEOS_KEY_G      0x0022u
#define PEOS_KEY_H      0x0023u
#define PEOS_KEY_J      0x0024u
#define PEOS_KEY_K      0x0025u
#define PEOS_KEY_L      0x0026u
#define PEOS_KEY_Z      0x002Cu
#define PEOS_KEY_X      0x002Du
#define PEOS_KEY_C      0x002Eu
#define PEOS_KEY_V      0x002Fu
#define PEOS_KEY_B      0x0030u
#define PEOS_KEY_N      0x0031u
#define PEOS_KEY_M      0x0032u
#define PEOS_KEY_SPACE  0x0039u
#define PEOS_KEY_CAPSLOCK 0x003Au
#define PEOS_KEY_BACKSPACE 0x000Eu
#define PEOS_KEY_TAB    0x000Fu
#define PEOS_KEY_ENTER  0x001Cu
#define PEOS_KEY_LCTRL  0x001Du
#define PEOS_KEY_LSHIFT 0x002Au
#define PEOS_KEY_RSHIFT 0x0036u
#define PEOS_KEY_LALT   0x0038u
#define PEOS_KEY_UP     0xE048u
#define PEOS_KEY_LEFT   0xE04Bu
#define PEOS_KEY_RIGHT  0xE04Du
#define PEOS_KEY_DOWN   0xE050u
#define PEOS_KEY_HOME   0xE047u
#define PEOS_KEY_END    0xE04Fu
#define PEOS_KEY_RCTRL  0xE01Du
#define PEOS_KEY_RALT   0xE038u
#define PEOS_KEY_LSUPER 0xE05Bu
#define PEOS_KEY_RSUPER 0xE05Cu
#define PEOS_KEY_DELETE 0xE053u   /* Canc: deletes (to the right in a field; a list's item, asked first) */
#define PEOS_KEY_PGUP   0xE049u
#define PEOS_KEY_PGDN   0xE051u
#define PEOS_KEY_F2     0x003Cu   /* renames, in lists */
#define PEOS_KEY_F5     0x003Fu   /* reloads */
#define PEOS_KEY_KP_ENTER 0xE01Cu
// The media keys (set-1 codes, as a PS/2 keyboard sends them), and two of
// PeOS's own for the screen's light (the Touch Bar's keys on a MacBook).
#define PEOS_KEY_MUTE        0xE020u
#define PEOS_KEY_VOLUME_DOWN 0xE02Eu
#define PEOS_KEY_VOLUME_UP   0xE030u
#define PEOS_KEY_LIGHT_DOWN  0xE070u
#define PEOS_KEY_LIGHT_UP    0xE071u

// Normalized extended keycodes (when E0 prefix is stripped).
#define PEOS_KEY_UP_NORM      0x0048u
#define PEOS_KEY_LEFT_NORM    0x004Bu
#define PEOS_KEY_RIGHT_NORM   0x004Du
#define PEOS_KEY_DOWN_NORM    0x0050u
#define PEOS_KEY_HOME_NORM    0x0047u
#define PEOS_KEY_END_NORM     0x004Fu
#define PEOS_KEY_PGUP_NORM    0x0049u
#define PEOS_KEY_PGDN_NORM    0x0051u
#define PEOS_KEY_DELETE_NORM  0x0053u
#define PEOS_KEY_KP_ENTER_NORM 0x001Cu
#define PEOS_KEY_RCTRL_NORM   0x001Du
#define PEOS_KEY_RALT_NORM    0x0038u
#define PEOS_KEY_LSUPER_NORM  0x005Bu
#define PEOS_KEY_RSUPER_NORM  0x005Cu
#ifdef __cplusplus
}
#endif
