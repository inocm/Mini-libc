// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>
#include <time.h>

unsigned int sleep(unsigned int seconds)
{
    struct timespec req;
    req.tv_sec = seconds;
    req.tv_nsec = 0;

    int result = nanosleep(&req, NULL);

    if (result == -1) {
        if (errno == EINTR) {
            return req.tv_sec;
        } else {
            return (unsigned int)-1;
        }
    }
    return 0;
}
