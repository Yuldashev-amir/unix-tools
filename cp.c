#include <sys/stat.h>
#include <unistd.h>
#include <limits.h>
#include <stdarg.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <getopt.h>
#include <stdlib.h>

#define BUF_SIZE 1024

int write_all(int fd, char * buffer, ssize_t buf_size);

static void die(const char * msg);

int main(int argc, char * argv[])
{
    int fd, copy, append, option, flags;
    char * buffer;
    ssize_t numRead;
    append = 0;
    while((option = getopt(argc, argv, "a")) != -1)
        switch(option)
        {
            case 'a':
                append = 1;
                break;
            default:
                break;
        }
    flags = O_RDWR | O_CREAT | (append ? O_APPEND : O_TRUNC);

    if(argc - optind != 2)
    {
        fprintf(stderr, "Usage: %s [-a] src dst\n", argv[0]);
        return 1;
    }

    buffer = malloc(BUF_SIZE);
    if(buffer == NULL)
        die("Malloc");

    fd = open(argv[optind], O_RDONLY);
    if(fd == -1)
        die("Open read\n");
    copy = open(argv[optind + 1], flags, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP);
    if(copy == -1)
        die("open write\n");
    while((numRead = read(fd, buffer, BUF_SIZE)) > 0)
        if((write_all(copy, buffer, numRead)) == -1)
            die("couldn`t write whole buffer");
    if(numRead == -1)
        die("Read error");
    if(close(fd) == -1)
        die("Close input");
    if(close(copy) == -1)
        die("Close output");
    free(buffer);

    exit(EXIT_SUCCESS);
}


int write_all(int fd, char * buffer, ssize_t buf_size)
{
    const char *p = buffer;
    size_t bytes = buf_size;
    while(bytes > 0)
    {
        ssize_t w = write(fd, p, bytes);
        if(w == -1)
        {
            if(errno == EINTR)
                continue;
            return -1;
        }
        p += w;
        bytes -= w;
    }
    return 0;
}

static void die(const char * msg)
{
    perror(msg);
    exit(EXIT_FAILURE);
}
