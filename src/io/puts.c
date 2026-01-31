// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

int puts(const char *str)
{
    size_t len = 0;
    while (str[len] != '\0') {
        len++;
    }

    if (write(1, str, len) == -1) {
        return -1;
    }

    if (write(1, "\n", 1) == -1) {
        return -1;
    }

    return 0;
}

