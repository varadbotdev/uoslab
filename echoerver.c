#include <sys/socket.h>
#include <netinet/in.h>
int main() {
    int s = socket(2, 1, 0);
    struct sockaddr_in a = {2, htons(8082), INADDR_ANY};
    bind(s, (void*)&a, sizeof(a));
    listen(s, 5);
    while (1) {
        int c = accept(s, 0, 0);
        char buf[100];
        int n = recv(c, buf, 100, 0);
        send(c, buf, n, 0);
        close(c);
    }
}

concurrent replace close(C)
if (!fork()) { send(c, buf, n, 0); close(c); exit(0); }
close(c);