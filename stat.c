#include <sys/stat.h>
#include <stdio.h>
int main() {
    struct stat s; stat("file.txt", &s);
    printf("Mode: %o\nSize: %ld\n", s.st_mode & 0777, s.st_size);
}


#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
int main() {
    int fd = open("file.txt", O_RDONLY);
    struct stat s; fstat(fd, &s);
    printf("Mode: %o\nSize: %ld\n", s.st_mode & 0777, s.st_size);
    close(fd);
}