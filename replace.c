#include <stdio.h>
#define MAX 100

int main() {
    int ref[] = {7,0,1,2,0,3,0,4,2,3,0,3,2};
    int n = 13, frames = 3, pgflt = 0;
    int f[MAX], used[MAX] = {0};

    // FIFO
    for (int i = 0; i < n; i++) {
        int hit = 0;
        for (int j = 0; j < frames; j++) if (f[j] == ref[i]) { hit = 1; break; }
        if (!hit) {
            f[pgflt % frames] = ref[i];
            pgflt++;
        }
    }
    printf("FIFO: %d faults\n", pgflt);

    // LRU (approximate with counter)
    pgflt = 0;
    int time = 0, counter[MAX] = {0};
    for (int i = 0; i < n; i++) {
        int hit = 0, lru = 0;
        for (int j = 0; j < frames; j++) {
            if (f[j] == ref[i]) { hit = 1; counter[j] = ++time; break; }
        }
        if (!hit) {
            for (int j = 0; j < frames; j++)
                if (counter[j] < counter[lru]) lru = j;
            f[lru] = ref[i];
            counter[lru] = ++time;
            pgflt++;
        }
    }
    printf("LRU: %d faults\n", pgflt);

    // Optimal (look ahead)
    pgflt = 0;
    for (int i = 0; i < n; i++) {
        int hit = 0;
        for (int j = 0; j < frames; j++) if (f[j] == ref[i]) { hit = 1; break; }
        if (!hit) {
            int farthest = i, replace = 0;
            for (int j = 0; j < frames; j++) {
                int k;
                for (k = i + 1; k < n; k++) if (f[j] == ref[k]) break;
                if (k > farthest) { farthest = k; replace = j; }
            }
            f[replace] = ref[i];
            pgflt++;
        }
    }
    printf("Optimal: %d faults\n", pgflt);
    return 0;
}