#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int *arr = (int *)malloc(n * sizeof(int));
    int *output = (int *)malloc(n * sizeof(int));
    int count[101] = {0};
    int freq[101] = {0};

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
        count[arr[i]]++;
        freq[arr[i]]++;
    }

    for (int val = 0; val <= 100; val++) {
        if (freq[val] > 0) {
            printf("Mark %d: %d\n", val, freq[val]);
        }
    }

    for (int i = 1; i <= 100; i++) {
        count[i] += count[i - 1];
    }

    for (int i = n - 1; i >= 0; i--) {
        output[count[arr[i]] - 1] = arr[i];
        count[arr[i]]--;
    }

    for (int i = 0; i < n; i++) {
        printf("%d%s", output[i], (i == n - 1) ? "" : " ");
    }
    printf("\n");

    free(arr);
    free(output);
    return 0;
}
