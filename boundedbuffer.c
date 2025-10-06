#include <sys/shm.h>
#include <sys/sem.h>
union semun { int val; } arg;
int main() {
    int shmid = shmget(2222, sizeof(int), 0666|IPC_CREAT);
    int *item = shmat(shmid, 0, 0);
    int semid = semget(2200, 3, 0666|IPC_CREAT);
    arg.val = 1; semctl(semid, 0, SETVAL, arg); // mutex
    arg.val = 1; semctl(semid, 1, SETVAL, arg); // empty
    arg.val = 0; semctl(semid, 2, SETVAL, arg); // full
    if (!fork()) {
        for (int i = 1; i <= 2; i++) {
            struct sembuf ops[] = {{1,-1,0}, {0,-1,0}};
            semop(semid, ops, 2);
            *item = i;
            struct sembuf op = {2,1,0}; semop(semid, &op, 1);
        }
    } else if (!fork()) {
        for (int i = 3; i <= 4; i++) {
            struct sembuf ops[] = {{1,-1,0}, {0,-1,0}};
            semop(semid, ops, 2);
            *item = i;
            struct sembuf op = {2,1,0}; semop(semid, &op, 1);
        }
    } else if (!fork()) {
        for (int i = 0; i < 2; i++) {
            struct sembuf ops[] = {{2,-1,0}, {0,-1,0}};
            semop(semid, ops, 2);
            write(1, item, sizeof(int));
            struct sembuf op = {1,1,0}; semop(semid, &op, 1);
        }
    } else {
        for (int i = 0; i < 2; i++) {
            struct sembuf ops[] = {{2,-1,0}, {0,-1,0}};
            semop(semid, ops, 2);
            write(1, item, sizeof(int));
            struct sembuf op = {1,1,0}; semop(semid, &op, 1);
        }
    }
}