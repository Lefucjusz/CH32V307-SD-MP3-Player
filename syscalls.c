#include <ff.h>
#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* Defines */
#define MAX_OPENED_FILES 5
#define FIRST_HANDLE 3

/* Variables */
static FIL *file_handles[MAX_OPENED_FILES];

/* Functions */
static FIL *get_file_handle(int fd)
{
    const int index = fd - FIRST_HANDLE;

    if ((index < 0) || (index >= MAX_OPENED_FILES)) {
        errno = EBADF;
        return NULL;
    }

    FIL *file = file_handles[index];
    if (file == NULL) {
        errno = EBADF;
    }

    return file;
}

static int find_free_handle(void)
{
    int handle = -1;

    for (size_t i = 0; i < MAX_OPENED_FILES; ++i) {
        if (file_handles[i] == NULL) {
            handle = i;
            break;
        }
    }

    return handle;
}

/* Dummy weak UART Tx and Rx functions */
__attribute__((weak)) char __io_getchar(void)
{
    return 0;
}

__attribute__((weak)) void __io_putchar(char ch)
{

}

int _read(int file, char *ptr, int len)
{
    /* STDIN is routed to UART */
    if (file == 0) {
        for (int i = 0; i < len; ++i) {
            ptr[i] = __io_getchar();
        }
        return len;
    }

    FIL *handle = get_file_handle(file);
    if (handle == NULL) {
        return -1;
    }

    UINT bytes_read;
    FRESULT ret = f_read(handle, ptr, len, &bytes_read);
    if (ret != FR_OK) {
        errno = EIO;
        return -1;
    }

    return bytes_read;
}

int _write(int file, char *ptr, int len)
{
    /* Redirect STDOUT and STDERR to UART */
    if ((file == 1) || (file == 2)) {
        for (int i = 0; i < len; ++i) {
            __io_putchar(ptr[i]);
        }
        return len;
    }

#if FF_FS_READONLY == 0
    FIL *handle = get_file_handle(file);
    if (handle == NULL) {
        return -1;
    }

    UINT bytes_written;
    const FRESULT ret = f_write(handle, ptr, len, &bytes_written);
    if (ret != FR_OK) {
        errno = EIO;
        return -1;
    }

    return bytes_written;
#else
    return 0;
#endif
}

int _open(char *path, int flags, ...)
{
    const int index = find_free_handle();

    if (index < 0) {
        errno = ENFILE;
        return -1;
    }

    FIL *file = calloc(1, sizeof(*file));
    if (file == NULL) {
        errno = ENOMEM;
        return -1;
    }

    BYTE ff_mode;

    switch (flags & O_ACCMODE) {
        case O_RDONLY:
            ff_mode = FA_READ;
            break;
        case O_WRONLY:
            ff_mode = FA_WRITE;
            break;
        case O_RDWR:
            ff_mode = FA_READ | FA_WRITE;
            break;
        default:
            ff_mode = 0;
            break;
    }

    if (flags & O_CREAT) {
        ff_mode |= FA_CREATE_ALWAYS;
    }
    else if (flags & O_APPEND) {
        ff_mode |= FA_OPEN_APPEND;
    }

    const FRESULT ret = f_open(file, path, ff_mode);
    if (ret != FR_OK) {
        free(file);
        errno = EIO;
        return -1;
    }

    file_handles[index] = file;

    return index + FIRST_HANDLE;
}

int _close(int file)
{
    FIL *handle = get_file_handle(file);
    if (handle == NULL) {
        return -1;
    }

    FRESULT ret = f_close(handle);
    if (ret != FR_OK) {
        errno = EIO;
        ret = -1;
    }

    free(handle);
    file_handles[file - FIRST_HANDLE] = NULL;

    return ret;
}

int _fstat(int file, struct stat *st)
{
    return -ENOTSUP;
}

int _isatty(int file)
{
    return 1;
}

int _lseek(int file, int ptr, int dir)
{
    FRESULT ret;
    FSIZE_t pos, size;

    FIL *handle = get_file_handle(file);
    if (handle == NULL) {
        errno = EBADF;
        return -1;
    }

    switch (dir) {
        case SEEK_SET:
            ret = f_lseek(handle, ptr);
            break;
        case SEEK_CUR:
            pos = f_tell(handle);
            ret = f_lseek(handle, pos + ptr);
            break;
        case SEEK_END:
            size = f_size(handle);
            ret = f_lseek(handle, size + ptr);
            break;
        default:
            ret = FR_INVALID_PARAMETER;
            break;
    }

    if (ret != FR_OK) {
        errno = EIO;
        return -1;
    }

    return f_tell(handle);
}

int _getpid(void)
{
    return 1;
}

int _kill(int pid, int sig)
{
    errno = EINVAL;
    return -1;
}

void *_sbrk(ptrdiff_t incr)
{
    extern char _end[];
    extern char _heap_end[];
    static char *curbrk = _end;

    if ((curbrk + incr < _end) || (curbrk + incr > _heap_end)) {
        return (void *)-1;
    }

    curbrk += incr;
    return curbrk - incr;
}
