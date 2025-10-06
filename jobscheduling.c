#include <sys/msg.h>
struct msg { long type; int op, n; } m = {1, 1, 5};
int main() {
    int q = msgget(6060, 0666|IPC_CREAT);
    msgsnd(q, &m, sizeof(m)-sizeof(long), 0);
}


server
#include <sys/msg.h>
long fact(int n) { return n <= 1 ? 1 : n * fact(n-1); }
struct msg { long type; int op, n; } m;
int main() {
    int q = msgget(6060, 0666);
    msgrcv(q, &m, sizeof(m)-sizeof(long), 1, 0);
    long res = fact(m.n);
    write(1, &res, sizeof(res));
}