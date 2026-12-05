#ifndef EXTRA_DYNLIB_H
#define EXTRA_DYNLIB_H
#define X(name) extern char name##_fake[];
#include "extra_dynlib_list.h"
#undef X
extern int net_fail_fake(void);
extern int strerror_r_xsi(int err, char *buf, size_t len);
struct timespec;
extern int clock_gettime_bionic(int bionic_id, struct timespec *ts);
#endif
