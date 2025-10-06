#include <sys/msg.h>
#include <string.h>
struct msg { long type; char txt[100]; } m;
int main() {
    int q1 = msgget(1111, 0666 | IPC_CREAT);
    int q2 = msgget(2222, 0666 | IPC_CREAT);
    while (1) {
        read(0, m.txt, 100);
        msgsnd(q2, &m, strlen(m.txt)+1, 0);
        msgrcv(q1, &m, 100, 0, 0);
        write(1, m.txt, strlen(m.txt));
    }
}


rece

#include <sys/msg.h>
#include <string.h>
struct msg { long type; char txt[100]; } m;
int main() {
    int q1 = msgget(1111, 0666);
    int q2 = msgget(2222, 0666);
    while (1) {
        msgrcv(q2, &m, 100, 0, 0);
        write(1, m.txt, strlen(m.txt));
        read(0, m.txt, 100);
        msgsnd(q1, &m, strlen(m.txt)+1, 0);
    }
}