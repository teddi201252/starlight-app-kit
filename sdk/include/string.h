#pragma once
#include <stddef.h>
#include <stdint.h>
#include <strings.h>

void *memcpy(void *__restrict dest, const void *__restrict src, size_t n);
void *memmove(void *dest, const void *src, size_t n);
void *memset(void *s, int c, size_t n);
int memcmp(const void *s1, const void *s2, size_t n);
size_t strlen(const char *s);
int strcmp(const char *s1, const char *s2);
int strncmp(const char *s1, const char *s2, size_t n);
char *strcpy(char *dest, const char *src);
char *strncpy(char *dest, const char *src, size_t n);
char *strchr(const char *s, int c);
char *strrchr(const char *s, int c);
char *strstr(const char *h, const char *n);
void *memchr(const void *s, int c, size_t n);
size_t strcspn(const char *s, const char *reject);
size_t strspn(const char *s, const char *accept);
char *strerror(int error);
char *strcat(char *dest, const char *src);
char *strncat(char *dest, const char *src, size_t n);
char *strpbrk(const char *s, const char *accept);
char *strtok(char *s, const char *delim);
char *strtok_r(char *s, const char *delim, char **save);
char *strndup(const char *s, size_t n);
size_t strnlen(const char *s, size_t max);

int u32_to_str(uint32_t v, char *out, uint32_t cap);
int append_str(char *dst, uint32_t cap, uint32_t *off, const char *src);
int append_u32(char *dst, uint32_t cap, uint32_t *off, uint32_t value);
