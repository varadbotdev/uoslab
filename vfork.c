vfork
#include <unistd.h>
int main() {
    char login[20], pass[20];
    vfork();
    read(0, login, 20);
    _exit(0);
    read(0, pass, 20);
}


launchapp with fork
#include <unistd.h>
int main() {
    if (!fork()) execlp("gedit", "gedit", NULL);
}

with vfork
#include <unistd.h>
int main() {
    vfork();
    execlp("gedit", "gedit", NULL);
    _exit(0);
}



wiat+fork
#include <sys/wait.h>
#include <unistd.h>
int main() {
    if (!fork()) {
        sleep(1);
        write(1, "Child done\n", 11);
    } else {
        wait(0);
        write(1, "Parent continues\n", 17);
    }
}


    exit 
    #include <sys/wait.h>
#include <unistd.h>
int main() {
    if (!fork()) exit(42);
    int status;
    wait(&status);
    write(1, "Child exited\n", 13);
}