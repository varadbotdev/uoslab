#include <sys/msg.h>
struct msg { long type; char txt[20]; } m = {2, "Medium"};
int main() {
    int q = msgget(7070, 0666|IPC_CREAT);
    msgsnd(q, &m, 20, 0);
}

server.char
#include <sys/msg.h>
struct msg { long type; char txt[20]; } m;
int main() {
    int q = msgget(7070, 0666);
    for (long p = 1; p <= 3; p++) {
        if (!msgrcv(q, &m, 20, p, IPC_NOWAIT))
            write(1, m.txt, strlen(m.txt));
    }
}

