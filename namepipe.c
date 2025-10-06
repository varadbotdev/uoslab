#include <sys/stat.h>
#include <fcntl.h>
int main() {
    mkfifo("myfifo", 0666);
    int fd = open("myfifo", O_WRONLY);
    write(fd, "Hello\n", 6);
    close(fd);
}


receiver

#include <fcntl.h>
int main() {
    int fd = open("myfifo", O_RDONLY);
    char buf[100];
    read(fd, buf, 100);
    write(1, buf, 6);
    close(fd);
}