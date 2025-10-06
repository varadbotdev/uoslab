#include <stdio.h>
#include <stdlib.h>

int cmp(const void* a, const void* b) { return *(int*)a - *(int*)b; }

int main() {
    int rq[] = {98,183,37,122,14,124,65,67};
    int n = 8, head = 53, cyl = 200;

    // FCFS
    int total = 0, cur = head;
    for (int i = 0; i < n; i++) {
        total += abs(rq[i] - cur);
        cur = rq[i];
    }
    printf("FCFS: %d\n", total);

    // SCAN
    int arr[n+2]; arr[0] = 0; arr[n+1] = cyl-1;
    for (int i = 0; i < n; i++) arr[i+1] = rq[i];
    qsort(arr, n+2, sizeof(int), cmp);
    total = 0; cur = head;
    int dir = 1; // toward higher
    if (dir) {
        for (int i = 0; i < n+2; i++) if (arr[i] >= cur) {
            total += arr[i] - cur; cur = arr[i];
        }
        total += (cyl-1) - cur; cur = cyl-1;
        for (int i = n+1; i >= 0; i--) if (arr[i] < head) {
            total += cur - arr[i]; cur = arr[i];
        }
    }
    printf("SCAN: %d\n", total);

    // C-SCAN
    total = 0; cur = head;
    for (int i = 0; i < n+2; i++) if (arr[i] >= cur) {
        total += arr[i] - cur; cur = arr[i];
    }
    total += (cyl-1) - cur; cur = 0;
    total += arr[0] - cur; cur = arr[0];
    for (int i = 1; i < n+2 && arr[i] < head; i++) {
        total += arr[i] - cur; cur = arr[i];
    }
    printf("C-SCAN: %d\n", total);
    return 0;
}