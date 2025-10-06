input :
#include <sys/shm.h>
int main() {
    int id = shmget(8888, 100, 0666 | IPC_CREAT);
    int *p = shmat(id, 0, 0);
    p[0] = 5;
    p[1] = 3; p[2] = 1; p[3] = 4; p[4] = 2;
    shmdt(p);
}


sort.c
#include <sys/shm.h>
int main() {
    int id = shmget(8888, 100, 0666);
    int *p = shmat(id, 0, 0);
    int n = p[0], i, j, t;
    for (i = 1; i <= n; i++)
        for (j = i+1; j <= n; j++)
            if (p[i] > p[j]) {
                t = p[i]; p[i] = p[j]; p[j] = t;
            }
    shmdt(p);
}


dsi
#include <sys/shm.h>
#include <unistd.h>
int main() {
    int id = shmget(8888, 100, 0666);
    int *p = shmat(id, 0, 0);
    int n = p[0], i;
    for (i = 1; i <= n; i++) {
        write(1, &p[i], sizeof(int));
        write(1, " ", 1);
    }
    shmdt(p);
}