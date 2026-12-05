/*
 * Switch 2 (libounce) has no mmap. This is enough of it for mio, which maps
 * disc images and backup RAM files: a mapping is the file read into memory;
 * a shared writable one is written back by msync and munmap
 * (switch2/mman.cpp).
 */
#pragma once

#include <stddef.h>
#include <sys/types.h>

#define PROT_NONE 0x0
#define PROT_READ 0x1
#define PROT_WRITE 0x2
#define PROT_EXEC 0x4

#define MAP_SHARED 0x01
#define MAP_PRIVATE 0x02
#define MAP_ANONYMOUS 0x20
#define MAP_ANON MAP_ANONYMOUS
#define MAP_FAILED ((void *)-1)

#define MS_ASYNC 1
#define MS_SYNC 4

#ifdef __cplusplus
extern "C" {
#endif

void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset);
int munmap(void *addr, size_t length);
int msync(void *addr, size_t length, int flags);

#ifdef __cplusplus
}
#endif
