/* The disks as PeOS sees them (release 0.16.0): every disk and partition,
 * what is on it, where it is mounted; and a descriptor that becomes readable
 * when that changes (a stick in or out, a mount, an unmount).
 * Shared by the kernel (kernel/abi/disk_abi.h) and userland. Both calls need
 * the "mount" capability. */
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
#include <stddef.h>
#include <stdint.h>

/* Disks and partitions listed at most (64 since 2026-11-21: 16 left out the
 * sticks of a PC with four internal disks; the kernel lists USB ones first). */
#define PEOS_DISKS_MAX 64u

enum {
    PEOS_DISK_OTHER = 0,
    PEOS_DISK_USB = 1,
    PEOS_DISK_SATA = 2,      // AHCI
    PEOS_DISK_ATA = 3,
    PEOS_DISK_NVME = 4,
    PEOS_DISK_VIRTIO = 5,    // virtio-blk (a virtual machine's disk)
};

enum {
    PEOS_DISK_PARTITION = 1u << 0,       // a partition of `parent`
    PEOS_DISK_REMOVABLE = 1u << 1,       // USB
    PEOS_DISK_ESP = 1u << 2,             // an EFI system partition (MBR 0xEF, GPT's ESP)
    PEOS_DISK_HAS_PARTITIONS = 1u << 3,  // a whole disk with partitions
    PEOS_DISK_SYSTEM = 1u << 4,          // the disk of the root, or one of its partitions
    PEOS_DISK_BOOT = 1u << 5,            // the EFI partition this system started from
    PEOS_DISK_READ_ONLY = 1u << 6,       // nothing on it can be changed: the disk cannot be written,
                                         // or PeOS only reads its filesystem (apfs, ntfs) (1.0.0)
};

/* A partition's type, from its GPT type GUID or MBR type byte (release
 * 0.17.0): what it is for, even when PeOS cannot read what is on it. */
enum {
    PEOS_PART_NONE = 0,          // not a partition, or a type PeOS does not know
    PEOS_PART_EFI = 1,           // EFI system partition
    PEOS_PART_APFS = 2,          // Apple APFS (macOS)
    PEOS_PART_HFS = 3,           // Apple HFS+
    PEOS_PART_APPLE_BOOT = 4,    // Apple boot (Recovery)
    PEOS_PART_MS_BASIC = 5,      // Microsoft basic data (NTFS, exFAT, FAT)
    PEOS_PART_MS_RESERVED = 6,   // Microsoft reserved
    PEOS_PART_MS_RECOVERY = 7,   // Windows recovery
    PEOS_PART_LINUX = 8,         // Linux filesystem (also PeOS's root)
    PEOS_PART_LINUX_SWAP = 9,    // Linux swap
};

typedef struct {
    char name[24];          // "usb0p1"
    char parent[24];        // the whole disk of a partition ("usb0"), "" otherwise
    char fs[8];             // what is on it: "exfat", "fat32", "xfs", "minix", "apfs" and "ntfs" (read only), "" unknown
    char label[48];         // the volume's name (UTF-8), "" if none
    char mount[96];         // where it is mounted, "" if not
    uint64_t sector_count;
    uint32_t sector_size;
    uint8_t type;           // PEOS_DISK_*
    uint8_t flags;          // PEOS_DISK_PARTITION | ...
    uint8_t part_type;      // a partition's type in its table: PEOS_PART_* (0.17.0)
    uint8_t reserved;
    uint64_t total_bytes;   // a mounted one, with PEOS_DISKS_SPACE: its filesystem's size
    uint64_t free_bytes;    // and what is free on it (0 and 0 otherwise)
} peos_disk_info_t;

#define PEOS_DISKS_SPACE 1u   // peos_disks_ex: also the space of the mounted ones (it may read a FAT)

/* Every disk and partition (up to max); the count, or -1. */
int64_t peos_disks(peos_disk_info_t *out, uint64_t max);
/* The same, with PEOS_DISKS_SPACE: total and free bytes of the mounted ones
 * (slower: a FAT32 counts its free clusters). */
int64_t peos_disks_ex(peos_disk_info_t *out, uint64_t max, uint64_t flags);
/* A descriptor readable (PEOS_WAIT_READ) when the disks change; reading it
 * gives 8 bytes, a counter of the changes, and makes it unreadable again
 * until the next one. -1 if not allowed. */
int64_t peos_disks_watch(void);

/* The Disk Manager (the kernel's side: kernel/block/disk_admin.c). Tables,
 * partitions and filesystems changed in the caller's thread (seconds: only
 * metadata is written). Never on the disk PeOS runs from (PEOS_DISK_SYSTEM)
 * or on the EFI partition it started from (PEOS_DISK_BOOT), never on
 * something mounted (unmount it first). Afterwards the kernel reads the
 * disk's table again: peos_disks and peos_disks_watch see the change (a
 * moment later, from the disks' thread) and diskd may mount the new volume.
 * peos_disk_spaces needs "mount"; the others "disks.admin". */

/* A free space of a GPT disk, on whole MiBs. */
typedef struct {
    uint64_t first_lba, lba_count;
} peos_disk_space_t;

/* The free spaces of a whole disk (GPT; a disk with no table: one space,
 * the whole disk; an MBR table: -1, make a GPT first). Count, or -1. */
int64_t peos_disk_spaces(const char *disk, size_t len, peos_disk_space_t *out, size_t max);
/* A new empty GPT on a whole disk (everything on it lost; it replaces an
 * MBR too). 0 or -1. */
int64_t peos_disk_table_new(const char *disk, size_t len);
/* A new partition in a free space (first_lba and lba_count inside one
 * space, rounded in to whole MiBs) formatted with fs ("fat32", "exfat" or
 * "xfs"), label UTF-8 (may be ""; FAT32 and exFAT 11 characters, XFS 12
 * bytes). GPT type Microsoft basic data (FAT32, exFAT) or Linux filesystem
 * (XFS), named with the label. Its name ("usb0p2") into out. 0 or -1. */
int64_t peos_disk_part_new(const char *disk, size_t len, uint64_t first_lba, uint64_t lba_count,
                           const char *fs, const char *label, char *out, size_t out_cap);
/* A partition taken out of the table (its data lost). 0 or -1. */
int64_t peos_disk_part_delete(const char *part, size_t len);
/* A partition (or a whole disk without a table) formatted again: fs
 * "fat32", "exfat" or "xfs". A GPT partition gets the type and the name as
 * peos_disk_part_new gives them. 0 or -1. */
int64_t peos_disk_format(const char *dev, size_t len, const char *fs, const char *label);
/* A partition grown into the free space right after it, and its filesystem
 * with it (XFS; FAT32 and exFAT: refused for now). 0 or -1. */
int64_t peos_disk_part_grow(const char *part, size_t len);
/* What a whole disk's GPT is (1.0.0, phase 12), from
 * peos_disk_table_check. The table has two copies, at the start of the
 * disk (the primary, what firmware boots from) and at its end (the
 * backup). */
enum {
    PEOS_GPT_NONE = 0,            /* no GPT (an MBR, a filesystem, nothing) */
    PEOS_GPT_OK = 1,              /* both copies whole and the same */
    PEOS_GPT_PRIMARY_BROKEN = 2,  /* the start's copy broken, the backup whole */
    PEOS_GPT_BACKUP_BROKEN = 3,   /* the backup broken, the start's whole */
    PEOS_GPT_DIFFER = 4,          /* both whole, saying different things */
    PEOS_GPT_LOST = 5,            /* neither copy whole: only a new table */
};
/* The state of a whole disk's table: PEOS_GPT_*, or -1. Both need
 * "disks.admin". */
int64_t peos_disk_table_check(const char *disk, size_t len);
/* The table made whole from its healthy copy (PEOS_GPT_PRIMARY_BROKEN,
 * _BACKUP_BROKEN, _DIFFER: the start's copy kept); its partitions and
 * their files stay as they are. Refused with nothing healthy, on the
 * system's disk, and (when the start's copy is rewritten) while something
 * on the disk is mounted. 0 or -1. */
int64_t peos_disk_table_repair(const char *disk, size_t len);
/* Why the last of these calls failed (in this process: one buffer), for
 * the UI (English, one line); its length, 0 if none. */
int64_t peos_disk_error(char *out, size_t cap);

/* The system calls behind them. */
#define PEOS_DISK_ERR_MAX 128u
enum {
    PEOS_DISK_OP_TABLE_NEW = 1,
    PEOS_DISK_OP_PART_NEW = 2,
    PEOS_DISK_OP_PART_DELETE = 3,
    PEOS_DISK_OP_FORMAT = 4,
    PEOS_DISK_OP_PART_GROW = 5,
    PEOS_DISK_OP_TABLE_CHECK = 6,     /* returns PEOS_GPT_* */
    PEOS_DISK_OP_TABLE_REPAIR = 7,
};
typedef struct {
    uint32_t op;            /* PEOS_DISK_OP_* */
    uint32_t reserved;
    uint64_t dev, dev_len;  /* the disk or partition's name (not ended) */
    uint64_t first_lba, lba_count;
    uint64_t fs, label;     /* strings ended by 0 (label may be 0) */
    uint64_t out, out_cap;  /* PART_NEW: the new partition's name */
    uint64_t err, err_cap;  /* why it failed (PEOS_DISK_ERR_MAX is enough) */
} peos_disk_admin_args_t;

#ifdef __cplusplus
}
#endif
