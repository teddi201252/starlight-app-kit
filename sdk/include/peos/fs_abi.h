/*
 * Symbolic links and the kinds of files (docs/peos_native_toolchain_plan.md,
 * section 16: PeOS builds itself, its tools want links and /dev/null).
 *
 * A symbolic link holds a path (its target), absolute or relative to the
 * folder the link is in. Every path the system is given follows the links in
 * it, in every component, up to PEOS_LINK_MAX_HOPS links (then
 * PEOS_FS_ELOOP); the calls that act on a name itself (unlink, rename,
 * readlink, stat_ex with PEOS_STAT_NOFOLLOW) do not follow the last one.
 * A path a link leads to must be allowed by the caller's path scope like
 * the path it was given. Hard links: none.
 *
 *   peos_symlink(target, path)        PEOS_SYS_symlink (fs.write, path: w)
 *   peos_readlink(path, buf, cap)     PEOS_SYS_readlink (fs.read, path: r)
 *   peos_stat_ex(path, out, flags)    PEOS_SYS_stat_ex (fs.read, path: r)
 *
 * peos_set_mtime(path, ns), PEOS_SYS_set_mtime (fs.write, path: w): the time
 * a file or a folder was last written becomes the one given, as an archive
 * or a copy wants it; the next write makes it now again. Kept as finely as
 * the disk can (FAT32: 2 seconds, from 1980; exFAT: a second). Links are
 * followed. PEOS_FS_ENOTSUP where the disk keeps no times (minix).
 *
 * Links can be made on XFS and in the live session's RAM (and the live
 * root's tar can carry them); FAT32, exFAT, NTFS and APFS: PEOS_FS_ENOTSUP.
 *
 * /dev/null (reads nothing, swallows writes) and /dev/zero (reads zeros,
 * swallows writes) open from any program, write included, whatever its
 * path scope; their stat says PEOS_STAT_CHAR.
 */
#ifndef PEOS_FS_ABI_H
#define PEOS_FS_ABI_H

/* The longest path the system takes and gives, its NUL included: made
 * absolute, as it is given and wherever a link leads. A longer one is an
 * error (PEOS_FS_ENAMETOOLONG where the call says why), never cut. One name
 * in it is at most 255 bytes. 256 until 2026-12-22. */
#define PEOS_PATH_MAX 1024u

/* peos_stat_t.kind */
#define PEOS_STAT_FILE 0u   /* a regular file */
#define PEOS_STAT_DIR  1u   /* a folder (is_dir is 1 too) */
#define PEOS_STAT_LINK 2u   /* a symbolic link: only with PEOS_STAT_NOFOLLOW; size: its target's length */
#define PEOS_STAT_CHAR 3u   /* a character device (/dev/null, /dev/zero) */

/* peos_stat_ex flags */
#define PEOS_STAT_NOFOLLOW 0x1u   /* the last component itself, not where it leads (lstat) */

/* What symlink, readlink, stat_ex, ftruncate and set_mtime return when they fail (negative). */
#define PEOS_FS_EFAIL        (-1)   /* anything else (an I/O error, out of memory) */
#define PEOS_FS_ENOENT       (-2)   /* a component is not there */
#define PEOS_FS_ELOOP        (-3)   /* more than PEOS_LINK_MAX_HOPS links */
#define PEOS_FS_ENOTSUP      (-4)   /* the filesystem cannot: no links (FAT32, exFAT, NTFS, APFS); peos_ftruncate of what is not a file on a disk */
#define PEOS_FS_EEXIST       (-5)   /* the name is taken */
#define PEOS_FS_EINVAL       (-6)   /* not a link (readlink), a bad argument */
#define PEOS_FS_EBUSY        (-7)   /* another program's lock is in the way (file_lock) */
#define PEOS_FS_EACCES       (-8)   /* not allowed: capability, path scope, a read-only disk */
#define PEOS_FS_ENAMETOOLONG (-9)   /* a path or a target too long */

/*
 * Locks (peos_file_lock, PEOS_SYS_file_lock, 2026-12-24; no capability: the
 * descriptor is the right). Programs that share a file agree with them on
 * who uses which bytes: any number may hold a range shared (to read), one
 * alone exclusive (to write). Only an agreement: reads and writes never look.
 *
 * A lock is of the whole program that takes it, whatever descriptor its
 * threads use; a new one replaces what the program had on those bytes, and
 * NONE gives them back. It goes by itself when the open file it was taken
 * through is closed and when the program ends, also killed; a computer
 * switched off leaves none. Programs it starts do not hold it.
 *
 * Shared wants a descriptor that reads, exclusive one that writes.
 */
#define PEOS_LOCK_NONE      0u
#define PEOS_LOCK_SHARED    1u
#define PEOS_LOCK_EXCLUSIVE 2u
/* flags */
#define PEOS_LOCK_WAIT 0x1u   /* wait for the lock in the way to go (else PEOS_FS_EBUSY at once); two
                               * programs each waiting for the other wait until one is ended */
#define PEOS_LOCK_TEST 0x2u   /* take nothing: say what is in the way */

typedef struct {
    unsigned long long start;
    unsigned long long len;   /* 0: to the end of the file, however long it gets */
    unsigned int mode;        /* PEOS_LOCK_* */
    unsigned int flags;
    int pid;                  /* out, with start, len and mode: the lock in the way, after PEOS_FS_EBUSY or
                               * TEST (then mode NONE: nothing is) */
    unsigned int pad;
} peos_file_lock_t;

#define PEOS_LINK_MAX_HOPS 40u
/* The longest target a link may hold (XFS keeps up to 1024). */
#define PEOS_LINK_TARGET_MAX 1023u

/* peos_readdir: or'ed into out_len, links come as "name/@" (a folder is
 * "name/", a file "name"). Without it a link comes as a plain "name". */
#define PEOS_READDIR_LINKS 0x80000000u

#endif
