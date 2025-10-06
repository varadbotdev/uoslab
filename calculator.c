#include <sys/shm.h>
#include <string.h>
int main() {
    int id = shmget(8080, 100, 0666|IPC_CREAT);
    char *p = shmat(id, 0, 0);
    p[0] = 10; p[1] = 5; p[2] = '+'; p[3] = 0;
    shmdt(p);
}
request.c


calculator.calculator#
include <sys/shm.h>
int main() {
    int id = shmget(8080, 100, 0666);
    char *p = shmat(id, 0, 0);
    int a = p[0], b = p[1], res;
    if (p[2] == '+') res = a + b;
    p[4] = res;
    shmdt(p);
}