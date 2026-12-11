/*
 * Switch 2 (libounce): newlib's sys/resource.h has no process priorities,
 * which ymir-core's util/process.cpp sets. libounce has none either: the
 * calls are no-ops (switch2/sched.cpp).
 */
#pragma once

#include_next <sys/resource.h>

#ifndef PRIO_PROCESS
    #define PRIO_PROCESS 0
#endif

#ifdef __cplusplus
extern "C" {
#endif

int setpriority(int which, id_t who, int prio);

#ifdef __cplusplus
}
#endif
