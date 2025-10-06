#include <stdio.h>
#include <stdlib.h>

typedef struct { int id, at, bt, pri, ct, tat, wt; } Process;

int cmp_fcfs(const void* a, const void* b) { return ((Process*)a)->at - ((Process*)b)->at; }
int cmp_sjf(const void* a, const void* b) { return ((Process*)a)->bt - ((Process*)b)->bt; }
int cmp_prio(const void* a, const void* b) { return ((Process*)a)->pri - ((Process*)b)->pri; }

void calc(Process p[], int n) {
    int t = 0;
    for (int i = 0; i < n; i++) {
        if (t < p[i].at) t = p[i].at;
        t += p[i].bt;
        p[i].ct = t;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
    }
    float awt = 0, att = 0;
    for (int i = 0; i < n; i++) { awt += p[i].wt; att += p[i].tat; }
    printf("AWT: %.2f, ATT: %.2f\n", awt/n, att/n);
}

int main() {
    int n; scanf("%d", &n);
    Process p[n];
    for (int i = 0; i < n; i++) {
        p[i].id = i;
        scanf("%d %d %d", &p[i].at, &p[i].bt, &p[i].pri);
    }

    // FCFS
    qsort(p, n, sizeof(Process), cmp_fcfs);
    calc(p, n);

    // SJF
    qsort(p, n, sizeof(Process), cmp_sjf);
    calc(p, n);

    // Priority (lower number = higher priority)
    qsort(p, n, sizeof(Process), cmp_prio);
    calc(p, n);
    return 0;
}