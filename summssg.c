#include <sys/msg.h>
struct msg { long type; int num; } m = {1, 0};
int main() {
    int q = msgget(5678, 0666 | IPC_CREAT);
    for (int i = 1; i <= 5; i++) {
        m.num = i;
        msgsnd(q, &m, sizeof(int), 0);
    }
    m.num = -1;
    msgsnd(q, &m, sizeof(int), 0);
}


rec
#include <sys/msg.h>
struct msg { long type; int num; } m;
int main() {
    int q = msgget(5678, 0666);
    int sum = 0;
    while (1) {
        msgrcv(q, &m, sizeof(int), 1, 0);
        if (m.num == -1) break;
        sum += m.num;
    }
    write(1, &sum, sizeof(sum));
}