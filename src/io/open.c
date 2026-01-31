// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

int open(const char *filename, int flags, ...) {
    if (filename == NULL) {
        errno = EINVAL;
        return -1;
    }

    mode_t mode = 0;

    if (flags & O_CREAT) {
        va_list args;
        va_start(args, flags);
        mode = va_arg(args, mode_t);
        va_end(args);
    }

    int result = syscall(2, filename, flags, mode);

    if (result <= -1) {
		errno = -result;
        return -1;
    }

    return result;
}



