#include <sys/shm.h>
#include <sys/sem.h>
union semun { int val; } arg;
#define N 5
int main() {
    int shmid = shmget(2020, sizeof(int)*(N+2), 0666|IPC_CREAT);
    int *buf = shmat(shmid, 0, 0);
    buf[N] = 0; buf[N+1] = 0;
    int semid = semget(3030, 3, 0666|IPC_CREAT);
    arg.val = 1; semctl(semid, 0, SETVAL, arg);
    arg.val = N; semctl(semid, 1, SETVAL, arg);
    arg.val = 0; semctl(semid, 2, SETVAL, arg);
    if (!fork()) {
        for (int i = 1; i <= 10; i++) {
            struct sembuf ops[2] = {{1,-1,0}, {0,-1,0}};
            semop(semid, ops, 2);
            buf[buf[N+1]] = i; buf[N+1] = (buf[N+1]+1)%N;
            struct sembuf op = {2,1,0}; semop(semid, &op, 1);
        }
    } else {
        for (int i = 1; i <= 10; i++) {
            struct sembuf ops[2] = {{2,-1,0}, {0,-1,0}};
            semop(semid, ops, 2);
            int x = buf[buf[N]]; buf[N] = (buf[N]+1)%N;
            write(1, &x, sizeof(x));
            struct sembuf op = {1,1,0}; semop(semid, &op, 1);
        }
    }
}