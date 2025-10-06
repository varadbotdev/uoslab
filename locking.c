#include <unistd.h>
#include <fcntl.h>
int main() {
    int fd = open("lock.txt", O_CREAT | O_WRONLY, 0666);
    lockf(fd, F_LOCK, 0);
    write(fd, "Locked\n", 7);
    sleep(5);
    lockf(fd, F_ULOCK, 0);
    close(fd);
}


#include <sys/file.h>
#include <fcntl.h>
int main() {
    int fd = open("flock.txt", O_CREAT | O_WRONLY, 0666);
    flock(fd, LOCK_EX);
    write(fd, "Flocked\n", 8);
    sleep(5);
    flock(fd, LOCK_UN);
    close(fd);
}