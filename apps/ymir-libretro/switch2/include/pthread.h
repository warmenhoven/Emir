/*
 * Switch 2 (libounce): newlib declares no thread scheduling parameters,
 * which ymir-core's util/process.cpp sets. libounce has none either: the
 * calls are no-ops (switch2/sched.cpp).
 */
#pragma once

#include_next <pthread.h>
#include <sched.h>

#ifdef __cplusplus
extern "C" {
#endif

int pthread_getschedparam(pthread_t thread, int *policy, struct sched_param *param);
int pthread_setschedparam(pthread_t thread, int policy, const struct sched_param *param);
int sched_get_priority_max(int policy);

#ifdef __cplusplus
}
#endif
