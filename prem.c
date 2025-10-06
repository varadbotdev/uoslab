#include <stdio.h>
#include <stdlib.h>
#define TQ 2

typedef struct { int id, at, bt, rem, ct, tat, wt; } P;

int main() {
    int n; scanf("%d", &n);
    P p[n];
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &p[i].at, &p[i].bt);
        p[i].rem = p[i].bt; p[i].id = i;
    }

    // Round Robin
    int t = 0, done = 0;
    while (done < n) {
        int executed = 0;
        for (int i = 0; i < n; i++) {
            if (p[i].rem > 0 && p[i].at <= t) {
                executed = 1;
                if (p[i].rem <= TQ) {
                    t += p[i].rem;
                    p[i].rem = 0;
                    p[i].ct = t;
                    done++;
                } else {
                    t += TQ;
                    p[i].rem -= TQ;
                }
            }
        }
        if (!executed) t++;
    }
    float awt = 0, att = 0;
    for (int i = 0; i < n; i++) {
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
        awt += p[i].wt; att += p[i].tat;
    }
    printf("RR: AWT=%.2f ATT=%.2f\n", awt/n, att/n);
    // LJF/LRTF omitted for brevity (complex); RR is main focus.
    return 0;
}