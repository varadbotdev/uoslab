#include <sys/socket.h>
#include <netinet/in.h>
#define MAX 10
int clients[MAX], nc = 0;
void broadcast(char *msg, int sender) {
    for (int i = 0; i < nc; i++)
        if (clients[i] != sender)
            send(clients[i], msg, strlen(msg), 0);
}
int main() {
    int s = socket(2, 1, 0);
    struct sockaddr_in a = {2, htons(9003), INADDR_ANY};
    bind(s, (void*)&a, sizeof(a));
    listen(s, MAX);
    while (1) {
        int c = accept(s, 0, 0);
        clients[nc++] = c;
        if (!fork()) {
            char buf[100];
            while (1) {
                int n = recv(c, buf, 100, 0);
                if (n <= 0) break;
                broadcast(buf, c);
            }
            close(c); return 0;
        }
        close(c);
    }
}