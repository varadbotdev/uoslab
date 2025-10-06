#include <stdio.h>
#define MAX 100

int main() {
    int holes[] = {100, 500, 200, 300, 600};
    int procs[] = {212, 417, 112, 426};
    int n = 5, m = 4;

    // First Fit
    int ff[MAX]; for (int i = 0; i < n; i++) ff[i] = holes[i];
    for (int i = 0; i < m; i++) {
        int alloc = 0;
        for (int j = 0; j < n; j++) {
            if (ff[j] >= procs[i]) { ff[j] -= procs[i]; alloc = 1; break; }
        }
        if (!alloc) printf("FF: P%d not allocated\n", i);
    }

    // Best Fit
    int bf[MAX]; for (int i = 0; i < n; i++) bf[i] = holes[i];
    for (int i = 0; i < m; i++) {
        int best = -1;
        for (int j = 0; j < n; j++) {
            if (bf[j] >= procs[i] && (best == -1 || bf[j] < bf[best]))
                best = j;
        }
        if (best != -1) bf[best] -= procs[i];
        else printf("BF: P%d not allocated\n", i);
    }

    // Worst Fit
    int wf[MAX]; for (int i = 0; i < n; i++) wf[i] = holes[i];
    for (int i = 0; i < m; i++) {
        int worst = -1;
        for (int j = 0; j < n; j++) {
            if (wf[j] >= procs[i] && (worst == -1 || wf[j] > wf[worst]))
                worst = j;
        }
        if (worst != -1) wf[worst] -= procs[i];
        else printf("WF: P%d not allocated\n", i);
    }
    return 0;
}