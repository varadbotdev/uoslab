#include <sys/shm.h>
#include <string.h>
int main() {
    int id = shmget(9999, 100, 0666 | IPC_CREAT);
    char *p = shmat(id, 0, 0);
    strcpy(p, "Hello from writer");
    shmdt(p);
}

rec
#include <sys/shm.h>
int main() {
    int id = shmget(9999, 100, 0666);
    char *p = shmat(id, 0, 0);
    write(1, p, 17);
    shmdt(p);
}