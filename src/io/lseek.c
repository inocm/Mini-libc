// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>


off_t lseek(int fd, off_t offset, int whence) {
    if (fd < 0) {
        errno = EBADF;
        return -1;
    }

    if (whence != SEEK_SET && whence != SEEK_CUR && whence != SEEK_END) {
        errno = EINVAL;
        return -1;
    }

    if (whence == SEEK_SET && offset < 0) {
        errno = EINVAL;
        return -1;
    }

    if (whence == SEEK_CUR) {
        off_t current_pos = syscall(8, fd, 0, SEEK_CUR);
        if (current_pos == (off_t)-1) {
            return -1;
        }

        if ((current_pos + offset) < 0) {
            errno = EINVAL;
            return -1;
        }
    }

    off_t result = syscall(8, fd, offset, whence);

    if (result == (off_t)-1) {
        return -1;
    }

    return result;
}


