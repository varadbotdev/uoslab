#include <unistd.h>
int main() {
    char c;
    while (read(0, &c, 1)) {
        if (c >= 'A' && c <= 'Z') c += 32;
        write(1, &c, 1);
    }
}