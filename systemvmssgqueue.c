#include <sys/msg.h>
#include <string.h>
struct msg { long type; char txt[20]; } m = {1, "Hello"};
int main() {
    int q = msgget(1234, 0666 | IPC_CREAT);
    msgsnd(q, &m, strlen(m.txt)+1, 0);
}


rece
#include <sys/msg.h>
struct msg { long type; char txt[20]; } m;
int main() {
    int q = msgget(1234, 0666);
    msgrcv(q, &m, 20, 1, 0);
    write(1, m.txt, 6);
}