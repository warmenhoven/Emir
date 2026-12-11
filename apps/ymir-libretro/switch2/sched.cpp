// Switch 2 (libounce): process and thread priorities, which ymir-core asks
// for, do not exist there. Declared in switch2/include.
#include <pthread.h>
#include <sys/resource.h>

extern "C" int setpriority(int, id_t, int) {
    return 0;
}

extern "C" int pthread_getschedparam(pthread_t, int *policy, struct sched_param *param) {
    if (policy)
        *policy = 0;
    if (param)
        param->sched_priority = 0;
    return 0;
}

extern "C" int pthread_setschedparam(pthread_t, int, const struct sched_param *) {
    return 0;
}

extern "C" int sched_get_priority_max(int) {
    return 0;
}
