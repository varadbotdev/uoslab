#include <sys/shm.h>
int main() {
    int id = shmget(7777, 30, 0666 | IPC_CREAT);
    char *p = shmat(id, 0, 0);
    for (int i = 0; i < 26; i++) p[i] = 'A' + i;
    p[26] = '\0';
    shmdt(p);
}


filewriter.char
#include <sys/shm.h>
#include <fcntl.h>
int main() {
    int id = shmget(7777, 30, 0666);
    char *p = shmat(id, 0, 0);
    int fd = open("output.txt", O_CREAT | O_WRONLY, 0666);
    write(fd, p, 26);
    close(fd);
    shmdt(p);
}