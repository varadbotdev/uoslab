#include <sys/sem.h>
#include <sys/shm.h>
union semun { int val; } arg;
int main() {
    int semid = semget(1010, 2, 0666 | IPC_CREAT);
    arg.val = 1; semctl(semid, 0, SETVAL, arg);
    arg.val = 0; semctl(semid, 1, SETVAL, arg);
    if (!fork()) {
        for (int i = 1; i <= 10; i += 2) {
            struct sembuf op = {1, -1, 0}; semop(semid, &op, 1);
            write(1, &i, sizeof(i));
            op.sem_num = 0; op.sem_op = 1; semop(semid, &op, 1);
        }
    } else {
        for (int i = 2; i <= 10; i += 2) {
            struct sembuf op = {0, -1, 0}; semop(semid, &op, 1);
            write(1, &i, sizeof(i));
            op.sem_num = 1; op.sem_op = 1; semop(semid, &op, 1);
        }
    }
}