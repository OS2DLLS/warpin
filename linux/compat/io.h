#pragma once

#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#ifndef O_BINARY
    #define O_BINARY 0
#endif
#ifndef S_IREAD
    #define S_IREAD S_IRUSR
#endif
#ifndef S_IWRITE
    #define S_IWRITE S_IWUSR
#endif

inline long _tell(int fd) { return (long)lseek(fd, 0, SEEK_CUR); }
inline long _filelength(int fd)
{
    struct stat st;
    if (fstat(fd, &st) != 0)
        return -1;
    return (long)st.st_size;
}
inline int _chsize(int fd, long size) { return ftruncate(fd, (off_t)size); }
