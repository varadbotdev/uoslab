#include <unistd.h>
int main() {
    for (int i = 0; i < 5; i++) {
        if (!fork()) {
            if (i == 0) write(1, "Add\n", 4);
            else if (i == 1) write(1, "Sub\n", 4);
            else if (i == 2) write(1, "Mul\n", 4);
            else if (i == 3) write(1, "Div\n", 4);
            else write(1, "Mod\n", 4);
            return 0;
        }
    }
    while (1); // keep parent alive
}