#include <sys/sem.h>
union semun { int val; } arg;
int main() {
    int semid = semget(2323, 4, 0666|IPC_CREAT);
    arg.val = 1; semctl(semid, 0, SETVAL, arg); // resource
    arg.val = 1; semctl(semid, 1, SETVAL, arg); // rmutex
    arg.val = 1; semctl(semid, 2, SETVAL, arg); // wmutex
    arg.val = 0; semctl(semid, 3, SETVAL, arg); // readTry
    if (!fork()) {
        struct sembuf ops[] = {{2,-1,0}, {0,-1,0}};
        semop(semid, ops, 2);
        // write
        struct sembuf op = {0,1,0}; semop(semid, &op, 1);
        op.sem_num = 2; op.sem_op = 1; semop(semid, &op, 1);
    } else {
        struct sembuf ops[] = {{3,-1,0}, {1,-1,0}};
        semop(semid, ops, 2);
        // read
        struct sembuf op = {1,1,0}; semop(semid, &op, 1);
        op.sem_num = 3; op.sem_op = 1; semop(semid, &op, 1);
    }
}