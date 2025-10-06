#include <stdio.h>
#define MAX 100

int main() {
    int n, at[MAX], bt[MAX], ct[MAX], wt[MAX], tat[MAX];
    float awt = 0, att = 0;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d %d", &at[i], &bt[i]);

    int done[MAX] = {0}, t = 0, completed = 0;
    while (completed < n) {
        int sel = -1;
        float max_ratio = -1;
        for (int i = 0; i < n; i++) {
            if (!done[i] && at[i] <= t) {
                float wt_temp = t - at[i];
                float ratio = (wt_temp + bt[i]) / (float)bt[i];
                if (ratio > max_ratio) { max_ratio = ratio; sel = i; }
            }
        }
        if (sel == -1) { t++; continue; }
        t += bt[sel];
        ct[sel] = t;
        tat[sel] = ct[sel] - at[sel];
        wt[sel] = tat[sel] - bt[sel];
        done[sel] = 1;
        completed++;
    }
    for (int i = 0; i < n; i++) { awt += wt[i]; att += tat[i]; }
    printf("AWT: %.2f, ATT: %.2f\n", awt/n, att/n);
    return 0;
}