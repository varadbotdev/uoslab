#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
long fact(int n) { return n <= 1 ? 1 : n * fact(n-1); }
void reverse(char *s) {
    int len = strlen(s), i;
    for (i = 0; i < len/2; i++) {
        char t = s[i]; s[i] = s[len-1-i]; s[len-1-i] = t;
    }
}
int main() {
    int s = socket(2, 1, 0);
    struct sockaddr_in a = {2, htons(9002), INADDR_ANY};
    bind(s, (void*)&a, sizeof(a));
    listen(s, 5);
    while (1) {
        int c = accept(s, 0, 0);
        char req[100]; recv(c, req, 100, 0);
        if (strncmp(req, "fact", 4) == 0) {
            int n = atoi(req+5);
            long res = fact(n);
            send(c, &res, sizeof(res), 0);
        } else if (strncmp(req, "rev", 3) == 0) {
            reverse(req+4);
            send(c, req+4, strlen(req+4), 0);
        }
        close(c);
    }
}