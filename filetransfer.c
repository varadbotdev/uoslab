sender
#include <sys/shm.h>
#include <fcntl.h>
int main() {
    int id = shmget(2020, 4096, 0666|IPC_CREAT);
    char *buf = shmat(id, 0, 0);
    int fd = open("input.txt", O_RDONLY);
    int n = read(fd, buf, 4096);
    close(fd);
    shmdt(buf);
}

receiver
#include <sys/shm.h>
#include <fcntl.h>
int main() {
    int id = shmget(2020, 4096, 0666);
    char *buf = shmat(id, 0, 0);
    int fd = open("output.txt", O_CREAT|O_WRONLY, 0666);
    write(fd, buf, 4096);
    close(fd);
    shmdt(buf);
}