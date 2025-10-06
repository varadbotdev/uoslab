#include <stdio.h>

int main() {
    int bt[] = {5, 3, 8, 6, 2}; // example burst times
    int n = 5, ct[5] = {0};
    int q1[] = {0,1,4}, q2[] = {2,3};
    int t = 0;
    for (int i = 0; i < 3; i++) { t += bt[q1[i]]; ct[q1[i]] = t; }
    for (int i = 0; i < 2; i++) { t += bt[q2[i]]; ct[q2[i]] = t; }

    float awt = 0, att = 0;
    for (int i = 0; i < 5; i++) {
        int tat = ct[i], wt = tat - bt[i];
        awt += wt; att += tat;
    }
    printf("AWT: %.2f, ATT: %.2f\n", awt/5, att/5);
    return 0;
}