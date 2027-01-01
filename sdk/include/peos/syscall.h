#pragma once
#include <stdint.h>
#include <stddef.h>

// PeOS syscall numbers (int 0x80 ABI).
enum {
    PEOS_SYS_write = 1, // rdi=fd, rsi=buf, rdx=len
    PEOS_SYS_sleep = 2, // rdi=ticks
    PEOS_SYS_exit  = 3, // rdi=code
    PEOS_SYS_read  = 4, // rdi=fd, rsi=buf, rdx=len
    PEOS_SYS_exec  = 5, // rdi=ptr, rsi=len
    PEOS_SYS_clear = 6, // no args
    PEOS_SYS_getpid = 7, // rax=pid
    PEOS_SYS_waitpid = 8, // rdi=pid, rsi=status_ptr, rdx=flags (PEOS_WAIT_NOHANG)
    PEOS_SYS_fopen = 9,  // rdi=ptr, rsi=len, rdx=flags
    PEOS_SYS_fread = 10, // rdi=fd, rsi=buf, rdx=len
    PEOS_SYS_fseek = 11, // rdi=fd, rsi=pos
    PEOS_SYS_fsize = 12, // rdi=fd
    PEOS_SYS_fclose = 13, // rdi=fd
    PEOS_SYS_execv = 14, // rdi=path_ptr, rsi=path_len, rdx=arg_str
    PEOS_SYS_chdir = 15, // rdi=path_ptr, rsi=path_len
    PEOS_SYS_getcwd = 16, // rdi=out_ptr, rsi=out_len
    PEOS_SYS_readdir = 17, // rdi=path_ptr, rsi=path_len, rdx=out_ptr, rcx=out_len
    PEOS_SYS_fwrite = 18, // rdi=fd, rsi=buf, rdx=len
    PEOS_SYS_mkdir = 19, // rdi=path_ptr, rsi=path_len
    PEOS_SYS_unlink = 20, // rdi=path_ptr, rsi=path_len
    PEOS_SYS_rmdir = 21, // rdi=path_ptr, rsi=path_len, rdx=flags
    PEOS_SYS_poweroff = 22, // no args
    PEOS_SYS_reboot = 23, // no args
    PEOS_SYS_time = 24, // rax=unix seconds
    PEOS_SYS_time_ns = 25, // rax=unix nanoseconds
    PEOS_SYS_hwinfo = 26, // rdi=ram_total_ptr, rsi=ram_free_ptr, rdx=disk_total_ptr, rcx=disk_free_ptr
    PEOS_SYS_brk = 27, // rdi=addr
    PEOS_SYS_mmap = 28, // rdi=addr, rsi=len, rdx=prot, rcx=flags, r8=fd, r9=off
    PEOS_SYS_munmap = 29, // rdi=addr, rsi=len
    PEOS_SYS_fbinfo = 30, // rdi=out_ptr, rsi=out_len
    PEOS_SYS_fbpresent = 31, // rdi=buf_ptr, rsi=buf_len, rdx=flags
    PEOS_SYS_input_poll = 32, // rdi=out_ptr, rsi=max_events
    PEOS_SYS_input_mode = 33, // rdi=mode (0=cooked, 1=raw)
    PEOS_SYS_audio_write = 34, // rdi=buf, rsi=len -> bytes written or -1
    PEOS_SYS_audio_stream_write = 35, // rdi=buf, rsi=len -> bytes written or -1
    PEOS_SYS_audio_stream_avail = 36, // rax=available bytes for writing
    /* 37: udp_socket, retired in milestone 4 (the network is netd's) */
    /* 38: udp_bind, retired in milestone 4 (the network is netd's) */
    /* 39: udp_sendto, retired in milestone 4 (the network is netd's) */
    /* 40: udp_recvfrom, retired in milestone 4 (the network is netd's) */
    /* 41: udp_close, retired in milestone 4 (the network is netd's) */
    /* 42: netcfg_get, retired in milestone 4 (the network is netd's) */
    /* 43: netcfg_set, retired in milestone 4 (the network is netd's) */
    /* 44: tcp_socket, retired in milestone 4 (the network is netd's) */
    /* 45: tcp_connect, retired in milestone 4 (the network is netd's) */
    /* 46: tcp_send, retired in milestone 4 (the network is netd's) */
    /* 47: tcp_recv, retired in milestone 4 (the network is netd's) */
    /* 48: tcp_close, retired in milestone 4 (the network is netd's) */
    /* 49: icmp_echo, retired in milestone 4 (the network is netd's) */
    PEOS_SYS_wifi_scan = 50, // rdi=scan_req_ptr, rsi=scan_req_len
    PEOS_SYS_wifi_connect = 51, // rdi=conn_ptr, rsi=conn_len
    PEOS_SYS_wifi_status = 52, // rdi=status_ptr, rsi=status_len
    PEOS_SYS_wifi_disconnect = 53, // no args
    PEOS_SYS_stat = 54, // rdi=path_ptr, rsi=path_len, rdx=out_ptr, rcx=out_len
    PEOS_SYS_input_mouse = 55, // rdi=out_ptr, rsi=out_len
    PEOS_SYS_rename = 56, // rdi=old_ptr, rsi=old_len, rdx=new_ptr, rcx=new_len
    PEOS_SYS_fbmap = 57, // rdi=out_ptr, rsi=out_len, rdx=flags
    PEOS_SYS_cursor_set_visible = 58, // rdi=visible
    PEOS_SYS_cursor_move_abs = 59, // rdi=x, rsi=y
    PEOS_SYS_cursor_set_image_rgba = 60, // rdi=rgba_ptr, rsi=len, rdx=width, rcx=height, r8=hot_x, r9=hot_y
    PEOS_SYS_fb_set_mode = 61, // rdi=width, rsi=height (0,0=host/default)
    PEOS_SYS_bootlog_snapshot = 62, // rdi=buf_ptr (0=only size), rsi=buf_len
    PEOS_SYS_audio_set_volume = 63, // rdi=volume (0..100)
    PEOS_SYS_pipe = 64, // rdi=out_ptr_to_u64_pair[2] -> 0/-1
    PEOS_SYS_spawnv = 65, // rdi=path_ptr, rsi=path_len, rdx=arg_str, rcx=stdin_fd, r8=stdout_fd, r9=stderr_fd
    PEOS_SYS_mount = 66, // rdi=dev_ptr, rsi=dev_len, rdx=mount_ptr, rcx=mount_len, r8=fs_ptr, r9=fs_len
    PEOS_SYS_umount = 67, // rdi=mount_ptr, rsi=mount_len
    PEOS_SYS_mounts = 68, // rdi=out_ptr, rsi=out_len
    PEOS_SYS_thread_spawn = 69, // rdi=entry, rsi=arg, rdx=stack_top
    PEOS_SYS_hwinfo_report = 70, // rdi=buf_ptr (0=only size), rsi=buf_len
    PEOS_SYS_audio_set_log_level = 71, // rdi=level (0=error..3=debug)
    PEOS_SYS_shm_create = 72, // rdi=len -> shm id or -1
    PEOS_SYS_shm_map = 73, // rdi=id, rsi=out_ptr, rdx=out_len -> 0/-1
    PEOS_SYS_shm_destroy = 74, // rdi=id -> 0/-1
    PEOS_SYS_install_list_disks = 75, // rdi=out_ptr (0=only count), rsi=max_entries -> count or -1
    PEOS_SYS_install_get_progress = 76, // rdi=out_ptr, rsi=out_len -> 0/-1
    PEOS_SYS_install_run = 77, // rdi=target_ptr, rsi=target_len -> 0/-1
    PEOS_SYS_cap_query = 78, // rdi=target_pid (0=self) -> capability mask or -1
    PEOS_SYS_cap_grant = 79, // rdi=target_pid, rsi=mask -> 0/-1
    PEOS_SYS_cap_revoke = 80, // rdi=target_pid, rsi=mask -> 0/-1
    PEOS_SYS_fbpresent_damage = 81, // rdi=frame, rsi=len, rdx=rects, rcx=count, r8=flags
    PEOS_SYS_cap_set_spawn_mask = 82, // rdi=mask -> 0/-1; ceiling for the next spawnv child (one-shot)
    PEOS_SYS_metrics = 83, // rdi=out_ptr, rsi=len (>= sizeof(peos_metrics_t)) -> bytes written or -1
    PEOS_SYS_path_scope_set = 84, // rdi=grants_ptr, rsi=count -> 0/-1; narrows this task's path scope
    PEOS_SYS_path_set_spawn_scope = 85, // rdi=grants_ptr, rsi=count -> 0/-1; path scope for the next spawnv child (one-shot)
    PEOS_SYS_path_scope_query = 86, // rdi=out_ptr (peos_path_scope_t) -> 0/-1
    PEOS_SYS_fd_restrict = 87,     // rdi=fd, rsi=rights to keep -> 0/-1
    PEOS_SYS_fd_rights = 88,       // rdi=fd -> rights or -1
    PEOS_SYS_spawn_set_fds = 89,   // rdi=peos_spawn_fd_t[], rsi=count -> 0/-1; for the next spawnv (one-shot)
    PEOS_SYS_wait = 90,            // rdi=peos_wait_item_t[], rsi=count, rdx=timeout_ns -> ready count, 0 on timeout, -1
    PEOS_SYS_timer_create = 91,    // -> fd or -1
    PEOS_SYS_timer_set = 92,       // rdi=fd, rsi=initial_ns (0 = disarm), rdx=interval_ns (0 = one-shot) -> 0/-1
    PEOS_SYS_proc_open = 93,       // rdi=pid of a direct child -> fd or -1
    PEOS_SYS_proc_end = 168,       // rdi=a process descriptor of proc_open -> 0, or -1: that child ends
    PEOS_SYS_channel_create = 94,  // rdi=int64_t[2] out -> 0/-1
    PEOS_SYS_channel_send = 95,    // rdi=fd, rsi=peos_channel_msg_t*, rdx=flags -> 0/AGAIN/CLOSED/-1
    PEOS_SYS_channel_recv = 96,    // rdi=fd, rsi=peos_channel_msg_t*, rdx=flags -> len/AGAIN/CLOSED/-1
    PEOS_SYS_shm_create_fd = 97,   // rdi=len -> fd or -1
    PEOS_SYS_shm_map_fd = 98,      // rdi=fd, rsi=out_ptr, rdx=out_len -> 0/-1 (read-only without WR)
    PEOS_SYS_shm_allow = 99,       // rdi=id, rsi=pid -> 0/-1; creator only
    PEOS_SYS_input_open = 100,     // -> fd of peos_input_record_t, or -1
    PEOS_SYS_audio_open = 101,     // -> fd for PCM playback (write, wait WRITE), or -1
    /* 102: net_socket, retired in milestone 4 (the network is netd's) */
    /* 103: net_bind, retired in milestone 4 (the network is netd's) */
    /* 104: net_connect, retired in milestone 4 (the network is netd's) */
    PEOS_SYS_nic_open = 105,       // rdi=index -> fd of whole Ethernet frames (exclusive), or -1
    PEOS_SYS_nic_info = 106,       // rdi=fd, rsi=peos_nic_info_t*, rdx=len -> 0/-1
    PEOS_SYS_svc_register = 107,   // rdi=name, rsi=len -> listening channel fd, or -1
    PEOS_SYS_svc_connect = 108,    // rdi=name, rsi=len -> channel fd to the service, -1, or PEOS_CHANNEL_AGAIN
    PEOS_SYS_sysinfo = 109,       // rdi=peos_sysinfo_t*, rsi=len -> bytes written or -1 (no capability)
    PEOS_SYS_proc_list = 110,     // rdi=peos_proc_info_t[], rsi=max -> count or -1 (no capability)
    PEOS_SYS_proc_kill = 111,     // rdi=pid -> 0/-1 (PEOS_CAP_MANAGE)
    PEOS_SYS_random = 112,        // rdi=buf, rsi=len (<= 65536) -> len or -1 (no capability)
    PEOS_SYS_mrelease = 113,      // rdi=addr, rsi=len, rdx=0 out / 1 back in -> 0 or -1 (no capability)
    PEOS_SYS_thread_exit = 114,   // rdi=code: ends this thread only (exit ends the process) (no capability)
    PEOS_SYS_tls_set = 115,       // rdi=this thread's %fs base -> 0 or -1 (no capability)
    PEOS_SYS_wake = 116,          // rdi=addr, rsi=n: wakes up to n waiting on that word -> how many (no capability)
    PEOS_SYS_disks = 117,         // rdi=peos_disk_info_t[], rsi=max, rdx=flags (PEOS_DISKS_SPACE) -> count or -1 (PEOS_CAP_MOUNT)
    PEOS_SYS_disks_watch = 118,   // -> fd readable when the disks change, or -1 (PEOS_CAP_MOUNT)
    PEOS_SYS_wifi_watch = 120,    // -> fd readable when the Wi-Fi changes (joined, link, errors), or -1 (PEOS_CAP_NETWORK)
    PEOS_SYS_acpi_table = 121,    // rdi=index, rsi=buf, rdx=len -> the table's whole length (copies what fits), or -1 (PEOS_CAP_DEBUG)
    PEOS_SYS_watchdog = 119,      // rdi=PEOS_WATCHDOG_STATUS/ON/OFF -> 1 on, 0 off, -1 (PEOS_CAP_DEBUG)
    /* The GPU (peos/gpu.h), all PEOS_CAP_GPU. */
    PEOS_SYS_gpu_open = 122,         // -> fd of the GPU, or -1 (none, or not ready)
    PEOS_SYS_gpu_info = 123,         // rdi=gpu fd, rsi=peos_gpu_info_t*, rdx=len -> 0/-1
    PEOS_SYS_gpu_vm_create = 124,    // rdi=gpu fd -> fd of a new GPU address space, or -1
    PEOS_SYS_gpu_bo_create = 125,    // rdi=gpu fd, rsi=size, rdx=flags -> the new buffer's number in gpu, or 0
    PEOS_SYS_gpu_bo_map = 126,       // rdi=gpu fd, rsi=buffer number, rdx=peos_gpu_map_t*, rcx=len -> 0/-1
    PEOS_SYS_gpu_vm_bind = 127,      // rdi=vm fd, rsi=peos_gpu_bind_t[], rdx=count -> 0/-1
    PEOS_SYS_gpu_queue_create = 128, // rdi=vm fd, rsi=engine -> fd of a new work queue, or -1
    PEOS_SYS_gpu_exec = 129,         // rdi=queue fd, rsi=peos_gpu_exec_t*, rdx=len -> fd "done", or -1
    PEOS_SYS_fd_dup = 130,           // rdi=fd -> a new descriptor of the same object, same rights, or -1 (no capability)
    PEOS_SYS_install_list_places = 131, // rdi=disk_ptr, rsi=disk_len, rdx=out_ptr, rcx=max -> count or -1 (install)
    PEOS_SYS_gpu_bo_close = 132,     // rdi=gpu fd, rsi=buffer number -> 0/-1 (gpu)
    PEOS_SYS_time_wall_ns = 133,     // -> the wall clock, unix nanoseconds (time_ns never jumps; this may)
    PEOS_SYS_time_set = 134,         // rdi=unix nanoseconds (UTC) -> 0/-1 (time)
    PEOS_SYS_backlight = 135,        // rdi=op (0 get, 1 set), rsi=permille -> permille, or -1 (no light) (power)
    PEOS_SYS_battery = 136,          // rdi=peos_battery_t*, rsi=len -> 0, or -1 (no battery)
    PEOS_SYS_gpu_res_create = 137,   // rdi=gpu fd, rsi=peos_gpu_res_t*, rdx=len -> buffer number, or 0 (gpu; virgl)
    PEOS_SYS_gpu_transfer = 138,     // rdi=gpu fd, rsi=peos_gpu_transfer_t*, rdx=len -> 0/-1 (gpu; virgl)
    PEOS_SYS_gpu_capset = 139,       // rdi=gpu fd, rsi=id | version << 32, rdx=buf, rcx=len -> its size, or -1 (gpu; virgl)
    PEOS_SYS_gpu_submit = 140,
    PEOS_SYS_fb_modes = 142,         // rdi=peos_fb_modes_t*, rsi=its size -> 0/-1 (display; peos/display.h)
    PEOS_SYS_proc_memory = 144,      // rdi=pid -> bytes of memory its address space holds, or -1 (no capability)
    PEOS_SYS_audio_info = 143,       // rdi=peos_audio_info_t*, rsi=its size -> 0/-1 (peos/audio_info.h)
    PEOS_SYS_audio_set_output = 145, // rdi=PEOS_AUDIO_OUT_SPEAKER or 0 (the headphones when in) -> 0/-1 (audio)
    PEOS_SYS_mic_open = 146,         // rdi=PEOS_MIC_* -> fd: read 48 kHz S16 stereo, wait READ; or -1 (microphone; peos/mic.h)
    PEOS_SYS_mic_info = 147,         // rdi=peos_mic_info_t*, rsi=its size -> 0/-1 (peos/mic.h)
    PEOS_SYS_audio_watch = 148,      // -> fd readable when a sound device comes or goes, a choice changes (peos/audio_info.h)
    PEOS_SYS_audio_choose = 149,     // rdi=PEOS_AUDIO_CHOOSE_*, rsi=name, rdx=len (0: automatic) -> 0/-1 (audio)
    PEOS_SYS_mic_set_volume = 150,   // rdi=0..100 (50: as it comes) -> 0/-1 (audio; peos/mic.h)
    PEOS_SYS_audio_devices = 151,    // rdi=peos_audio_device_t*, rsi=max -> how many there are, or -1 (peos/audio_info.h)
    PEOS_SYS_gamepad_open = 152,     // -> fd: read peos_gamepad_record_t, write peos_gamepad_cmd_t, wait READ; or -1 (gamepad; peos/gamepad.h)
    PEOS_SYS_bt_open = 153,          // rdi=adapter index or PEOS_BT_WATCH -> fd: HCI packets (H4) / peos_bt_info_t records, wait READ; or -1 (bluetooth; peos/bluetooth.h)
    PEOS_SYS_hid_create = 154,       // rdi=peos_hid_create_t* -> fd: write input reports, read peos_hid_output_t, wait READ; or -1 (bluetooth; peos/hid.h)
    PEOS_SYS_shm_view = 155,         // rdi=fd, rsi=offset, rdx=addr, rcx=len, r8=PEOS_PROT_*, r9=PEOS_MAP_FIXED or 0 -> addr, or -1 (descriptor's MAP; peos/peos.h)
    PEOS_SYS_shm_resize = 156,       // rdi=fd, rsi=len -> 0/-1 (shm; a descriptor with WR, no mapping or view of it)
    PEOS_SYS_thread_cpu_ns = 157,    // rdi=thread id (0: the caller; PEOS_THREADS_ALL: the whole process) -> ns of CPU it ran, or -1 (not a thread of this process)
    PEOS_SYS_camera_list = 158,      // rdi=peos_camera_info_t*, rsi=max -> how many cameras there are, or -1 (peos/camera.h)
    PEOS_SYS_camera_open = 159,      // rdi=camera id, rsi=fourcc, rdx=width, rcx=height, r8=fps (0: default) -> fd, wait READ; or -1, PEOS_CAMERA_ERR_* (camera)
    PEOS_SYS_camera_map = 160,       // rdi=camera fd, rsi=peos_shm_map_t* -> 0/-1: its frames' region mapped (peos/camera.h)
    PEOS_SYS_disk_spaces = 161,      // rdi=name, rsi=len, rdx=peos_disk_space_t*, rcx=max, r8=err, r9=err cap -> count or -1 (mount; peos/disks.h)
    PEOS_SYS_disk_admin = 162,       // rdi=peos_disk_admin_args_t*, rsi=its size -> 0/-1, why in args.err (disks.admin; peos/disks.h)
    PEOS_SYS_spawn = 163,   // rdi=peos_spawn_t*, rsi=sizeof -> pid/-1; argv, environment and descriptors at once (peos/event_abi.h)
    PEOS_SYS_symlink = 165,          // rdi=target, rsi=target_len, rdx=path, rcx=path_len -> 0 or PEOS_FS_* (fs.write; peos/fs_abi.h)
    PEOS_SYS_readlink = 166,         // rdi=path, rsi=path_len, rdx=buf, rcx=cap -> the target's length (copies what fits) or PEOS_FS_* (fs.read)
    PEOS_SYS_pipe_ex = 171,          // rdi=out u64[2], rsi=PEOS_PIPE_* -> 0/-1: a pipe, maybe a terminal's (peos/event_abi.h)
    PEOS_SYS_thread_suspend = 172,   // rdi=thread id -> 0/-1: another thread of this process stopped, its registers saved (peos/proc_abi.h)
    PEOS_SYS_thread_resume = 173,    // rdi=thread id -> 0/-1: one suspension undone; it goes on when none is left
    PEOS_SYS_set_mtime = 175,        // rdi=path, rsi=path_len, rdx=nanoseconds since 1970 -> 0 or PEOS_FS_*: when the file was last written, as said here (fs.write; peos/fs_abi.h)
    PEOS_SYS_audio_capture_open = 176, // -> fd: what the computer plays, read as a microphone (audio.capture; peos/mic.h)
    PEOS_SYS_disk_sync = 178,        // -> 0/-1: what was written so far is on the disks, out of their caches (fs.write)
    PEOS_SYS_path_scope_add = 179,   // rdi=pid, rsi=peos_path_grant_t* -> 0/-1: a folder the user chose, for a child (manage)
    PEOS_SYS_capture_leash = 180,    // rdi=a microphone's or a camera's fd -> fd: closed, that stream ends for whoever has it
    PEOS_SYS_fault_handler = 181,    // rdi=entry (0: none), rsi=user, rdx=stack (0: its own), rcx=size -> 0/-1: this thread's own faults go to it (jit; peos/fault_abi.h)
    PEOS_SYS_fault_return = 182,     // rdi=peos_fault_t*: the registers in it become this thread's; -1 when they cannot
    PEOS_SYS_file_lock = 177,        // rdi=fd, rsi=peos_file_lock_t*, rdx=its size -> 0 or PEOS_FS_*: some bytes of a file locked or given back (peos/fs_abi.h)
    PEOS_SYS_thread_regs = 174,      // rdi=thread id, rsi=peos_thread_regs_t*, rdx=its size -> 0/-1: a suspended thread's user registers
    PEOS_SYS_ftruncate = 170,        // rdi=fd, rsi=size -> 0 or PEOS_FS_*: the open file made that long (fs.write; peos/fs_abi.h)
    PEOS_SYS_fd_info = 169,          // rdi=fd, rsi=peos_fd_info_t*, rdx=its size -> 0 or -1: the caller's own descriptor (peos/event_abi.h)
    PEOS_SYS_stat_ex = 167,          // rdi=path, rsi=path_len, rdx=peos_stat_t*, rcx=its size, r8=PEOS_STAT_NOFOLLOW or 0 -> 0 or PEOS_FS_* (fs.read)
    PEOS_SYS_fd_dup_to = 164,        // rdi=fd, rsi=target -> target, or -1: target becomes a descriptor of fd's object (its old one closed), same rights
    PEOS_SYS_mprotect = 141,         // rdi=addr, rsi=len, rdx=PEOS_PROT_* (0, READ, READ|WRITE or READ|EXEC) -> 0, -1, or -2 when not mmap memory (EXEC: jit)       // rdi=gpu fd, rsi=cmd, rdx=len (bytes) -> fd "done", or -1 (gpu; virgl)
};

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

static inline uint64_t peos_syscall0(uint64_t n) {
    uint64_t ret;
    __asm__ volatile("int $0x80" : "=a"(ret) : "a"(n) : "memory");
    return ret;
}

static inline uint64_t peos_syscall1(uint64_t n, uint64_t a0) {
    uint64_t ret;
    __asm__ volatile("int $0x80" : "=a"(ret) : "a"(n), "D"(a0) : "memory");
    return ret;
}

static inline uint64_t peos_syscall2(uint64_t n, uint64_t a0, uint64_t a1) {
    uint64_t ret;
    __asm__ volatile("int $0x80" : "=a"(ret) : "a"(n), "D"(a0), "S"(a1) : "memory");
    return ret;
}

static inline uint64_t peos_syscall3(uint64_t n, uint64_t a0, uint64_t a1, uint64_t a2) {
    uint64_t ret;
    __asm__ volatile("int $0x80" : "=a"(ret) : "a"(n), "D"(a0), "S"(a1), "d"(a2) : "memory");
    return ret;
}

static inline uint64_t peos_syscall4(uint64_t n, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) {
    uint64_t ret;
    __asm__ volatile("int $0x80" : "=a"(ret) : "a"(n), "D"(a0), "S"(a1), "d"(a2), "c"(a3) : "memory");
    return ret;
}

static inline uint64_t peos_syscall6(uint64_t n, uint64_t a0, uint64_t a1, uint64_t a2,
                                     uint64_t a3, uint64_t a4, uint64_t a5) {
    register uint64_t r8 __asm__("r8") = a4;
    register uint64_t r9 __asm__("r9") = a5;
    uint64_t ret;
    __asm__ volatile("int $0x80"
                     : "=a"(ret)
                     : "a"(n), "D"(a0), "S"(a1), "d"(a2), "c"(a3), "r"(r8), "r"(r9)
                     : "memory");
    return ret;
}
