// Switch 2 (libounce): the C library declares sysconf but does not have it;
// libstdc++ (std::thread::hardware_concurrency) calls it.

#include <errno.h>
#include <unistd.h>

extern "C" long sysconf(int name) {
    switch (name) {
    case _SC_NPROCESSORS_CONF:
    case _SC_NPROCESSORS_ONLN:
        return 3; // the cores a Switch application gets; not measured on a Switch 2
    case _SC_PAGESIZE:
        return 4096;
    default:
        errno = EINVAL;
        return -1;
    }
}
