#include <ctype.h>
#include <fcntl.h>
#include <linux/limits.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <unistd.h>
#include <string.h>
#include <stdarg.h>
#include <getopt.h>
#define BUF_SIZE 1024

int main(int argc, char * argv[])
{
    int fd, ap, flags, option, append;
    char * buf;
    ssize_t numRead, numWrite;
    append = 0;

    if(argc < 2 || strcmp(argv[1], "--help") == 0)
        fprintf(stderr, "Using: %s [-a]\n", argv[0]);

    while((option = getopt(argc, argv, "a")) != -1)
        switch(option)
        {
            case 'a':
                append = 1;
                break;
            default:
                fprintf(stderr, "Usage %s [-a] file...\n", argv[0]);
                break;
        }


    flags = O_WRONLY | O_CREAT | (append ? O_APPEND : O_TRUNC);

    if(optind >= argc)
    {
        fprintf(stderr, "Usage: %s [-a] file...\n", argv[0]);
        return 1;
    }

    fd = STDIN_FILENO;

    ap = open(argv[optind], flags, S_IRUSR | S_IWUSR);
    if(ap == -1)
    {
     fprintf(stderr, "Open cmd");
     return 1;
    }

    buf = malloc(BUF_SIZE);
    if(buf == NULL)
    {
        fprintf(stderr, "malloc");
        return 1;
    }

    while((numRead = read(fd, buf, BUF_SIZE)) > 0)
    {
        if((numWrite = write(ap, buf, numRead)) == -1)
            fprintf(stderr, "Write");
        if(write(STDOUT_FILENO, buf, numRead) == -1)
            fprintf(stderr, "Output from write\n");
    }


    free(buf);
    close(fd);
    close(ap);

    exit(EXIT_SUCCESS);
}
