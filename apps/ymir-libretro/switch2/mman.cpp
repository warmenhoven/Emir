// Switch 2 (libounce): mmap for mio by reading the file into memory, and
// anonymous mappings (util::VirtualMemory) as zeroed memory; see
// include/sys/mman.h.

#include <sys/mman.h>

#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

#include <mutex>
#include <vector>

namespace {

struct Mapping {
    void *addr;
    size_t length;
    int fd; // a dup of the caller's descriptor, -1 when nothing is written back
    off_t offset;
};

std::mutex g_lock;
std::vector<Mapping> g_mappings;

bool ReadAt(int fd, off_t offset, void *buf, size_t length) {
    if (lseek(fd, offset, SEEK_SET) == (off_t)-1) {
        return false;
    }
    auto *p = static_cast<char *>(buf);
    while (length > 0) {
        const ssize_t n = read(fd, p, length);
        if (n < 0) {
            return false;
        }
        if (n == 0) {
            break; // past the end of the file: the rest stays zero
        }
        p += n;
        length -= n;
    }
    return true;
}

bool WriteAt(int fd, off_t offset, const void *buf, size_t length) {
    if (lseek(fd, offset, SEEK_SET) == (off_t)-1) {
        return false;
    }
    auto *p = static_cast<const char *>(buf);
    while (length > 0) {
        const ssize_t n = write(fd, p, length);
        if (n <= 0) {
            return false;
        }
        p += n;
        length -= n;
    }
    return true;
}

} // namespace

extern "C" void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset) {
    (void)addr;
    if (length == 0 || (fd < 0 && !(flags & MAP_ANONYMOUS))) {
        errno = EINVAL;
        return MAP_FAILED;
    }
    void *mem = calloc(1, length);
    if (mem == nullptr) {
        errno = ENOMEM;
        return MAP_FAILED;
    }
    if (flags & MAP_ANONYMOUS) {
        // zeroed memory, nothing behind it to write back
        std::lock_guard lock{g_lock};
        g_mappings.push_back({mem, length, -1, 0});
        return mem;
    }
    if (!ReadAt(fd, offset, mem, length)) {
        free(mem);
        errno = EIO;
        return MAP_FAILED;
    }
    int keep = -1;
    if ((flags & MAP_SHARED) && (prot & PROT_WRITE)) {
        keep = dup(fd);
    }
    std::lock_guard lock{g_lock};
    g_mappings.push_back({mem, length, keep, offset});
    return mem;
}

extern "C" int msync(void *addr, size_t length, int flags) {
    (void)length;
    (void)flags;
    std::lock_guard lock{g_lock};
    for (const Mapping &m : g_mappings) {
        if (m.addr == addr) {
            if (m.fd >= 0 && !WriteAt(m.fd, m.offset, m.addr, m.length)) {
                errno = EIO;
                return -1;
            }
            return 0;
        }
    }
    errno = EINVAL;
    return -1;
}

extern "C" int munmap(void *addr, size_t length) {
    (void)length;
    std::lock_guard lock{g_lock};
    for (auto it = g_mappings.begin(); it != g_mappings.end(); ++it) {
        if (it->addr == addr) {
            int result = 0;
            if (it->fd >= 0) {
                if (!WriteAt(it->fd, it->offset, it->addr, it->length)) {
                    result = -1;
                }
                close(it->fd);
            }
            free(it->addr);
            g_mappings.erase(it);
            return result;
        }
    }
    errno = EINVAL;
    return -1;
}
