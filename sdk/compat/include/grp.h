/* libpeos-compat: one group, as pwd.h has one user (busybox.c). */
#pragma once
#include <sys/types.h>
struct group {
    char *gr_name;
    char *gr_passwd;
    gid_t gr_gid;
    char **gr_mem;
};
#ifdef __cplusplus
extern "C" {
#endif
struct group *getgrgid(gid_t gid);
struct group *getgrnam(const char *name);
int getgroups(int size, gid_t list[]);
int initgroups(const char *user, gid_t group);
int setgroups(size_t size, const gid_t *list);
void setgrent(void);
void endgrent(void);
struct group *getgrent(void);
int getgrouplist(const char *user, gid_t group, gid_t *groups, int *ngroups);
#ifdef __cplusplus
}
#endif
