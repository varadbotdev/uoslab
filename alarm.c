#include <signal.h>
#include <unistd.h>
void h(int s) { write(1, "Timeout!\n", 9); _exit(0); }
int main() {
    signal(SIGALRM, h);
    alarm(3);
    char buf[10];
    read(0, buf, 10);
    write(1, "Got input\n", 10);
}
with input



#include <signal.h>
#include <unistd.h>
void h(int s) { write(1, "Wake up!\n", 9); }
int main() {
    signal(SIGALRM, h);
    alarm(5); // 5 seconds
    pause();
}