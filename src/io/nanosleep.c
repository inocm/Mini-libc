// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>
#include <time.h>

int nanosleep(const struct timespec *req, struct timespec *rem)
{
    int result = syscall(__NR_nanosleep, req, rem);

    if (result == -1) {
        return -1;
    }

    return 0;
}
