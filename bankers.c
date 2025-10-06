#include <stdio.h>

int main() {
    int n = 3, m = 3;
    int alloc[3][3] = {{0,1,0},{2,0,0},{3,0,2}};
    int max[3][3] = {{7,5,3},{3,2,2},{9,0,2}};
    int avail[3] = {3,3,2};
    int need[3][3], work[3], finish[3] = {0};

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    for (int i = 0; i < m; i++) work[i] = avail[i];

    int safe = 1;
    for (int count = 0; count < n; count++) {
        int found = 0;
        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                int j;
                for (j = 0; j < m; j++)
                    if (need[i][j] > work[j]) break;
                if (j == m) {
                    for (j = 0; j < m; j++) work[j] += alloc[i][j];
                    finish[i] = 1;
                    found = 1;
                }
            }
        }
        if (!found) { safe = 0; break; }
    }
    printf(safe ? "No deadlock\n" : "Deadlock detected\n");
    return 0;
}