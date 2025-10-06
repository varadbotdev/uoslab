#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
int main() {
    int s = socket(2, 1, 0);
    struct sockaddr_in a = {2, htons(8080), INADDR_ANY};
    bind(s, (void*)&a, sizeof(a));
    listen(s, 5);
    int c = accept(s, 0, 0);
    char buf[100];
    recv(c, buf, 100, 0);
    int len = strlen(buf);
    for (int i = 0; i < len/2; i++) {
        char t = buf[i]; buf[i] = buf[len-1-i]; buf[len-1-i] = t;
    }
    send(c, buf, len, 0);
    close(c); close(s);
}

client.char
#include <sys/socket.h>
#include <netinet/in.h>
int main() {
    int s = socket(2, 1, 0);
    struct sockaddr_in a = {2, htons(8080), inet_addr("127.0.0.1")};
    connect(s, (void*)&a, sizeof(a));
    char *msg = "hello";
    send(s, msg, 5, 0);
    char buf[100];
    recv(s, buf, 100, 0);
    write(1, buf, strlen(buf));
    close(s);
}

server.C
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in a;
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = INADDR_ANY;
    a.sin_port = htons(12345);
    bind(s, (struct sockaddr*)&a, sizeof(a));
    listen(s, 1);
    int c = accept(s, 0, 0);
    char b[1024];
    int n = read(c, b, sizeof(b));
    write(1, b, n);
    close(c);
    close(s);
}


client.C
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in a;
    a.sin_family = AF_INET;
    a.sin_port = htons(12345);
    inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
    connect(s, (struct sockaddr*)&a, sizeof(a));
    char *m = "hello server\n";
    write(s, m, strlen(m));
    close(s);
}
