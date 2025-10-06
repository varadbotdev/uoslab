#include <sys/sem.h>
#include <unistd.h>
union semun { int val; } arg;
int main() {
    int semid = semget(2121, 5, 0666|IPC_CREAT);
    for (int i = 0; i < 5; i++) { arg.val = 1; semctl(semid, i, SETVAL, arg); }
    int id = 0; // philosopher 0
    struct sembuf left = {id, -1, 0}, right = {(id+1)%5, -1, 0};
    semop(semid, &left, 1);
    semop(semid, &right, 1);
    // eat
    right.sem_op = 1; left.sem_op = 1;
    semop(semid, &right, 1);
    semop(semid, &left, 1);
}