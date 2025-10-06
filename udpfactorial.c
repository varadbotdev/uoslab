#include <sys/socket.h>
#include <netinet/in.h>
long fact(int n) { return n <= 1 ? 1 : n * fact(n-1); }
int main() {
    int s = socket(2, 2, 0);
    struct sockaddr_in a = {2, htons(8081), INADDR_ANY};
    bind(s, (void*)&a, sizeof(a));
    struct sockaddr_in c; socklen_t l = sizeof(c);
    int n; recvfrom(s, &n, sizeof(n), 0, (void*)&c, &l);
    long f = fact(n);
    sendto(s, &f, sizeof(f), 0, (void*)&c, l);
    close(s);
}


cleint

#include <sys/socket.h>
#include <netinet/in.h>
int main() {
    int s = socket(2, 2, 0);
    struct sockaddr_in a = {2, htons(8081), inet_addr("127.0.0.1")};
    int n = 5;
    sendto(s, &n, sizeof(n), 0, (void*)&a, sizeof(a));
    long f; recvfrom(s, &f, sizeof(f), 0, 0, 0);
    write(1, &f, sizeof(f));
    close(s);
}