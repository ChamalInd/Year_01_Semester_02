#include <stdio.h>

void countSortDigit(int arr[], int n, int exp) {
    int output[1000];
    int count[10] = {0};
    for (int i = 0; i < n; i++) {
        int digit = (arr[i] / exp) % 10;
        count[digit]++;
    }
    for (int i = 1; i < 10; i++) {
        count[i] += count[i - 1];
    }
    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % 10;
        output[count[digit] - 1] = arr[i];
        count[digit]--;
    }
    for (int i = 0; i < n; i++) {
        arr[i] = output[i];
    }
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int arr[1000];
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    const char *labels[] = {"Pass 1 (Units): ", "Pass 2 (Tens): ", "Pass 3 (Hundreds): "};
    int exps[] = {1, 10, 100};

    for (int p = 0; p < 3; p++) {
        countSortDigit(arr, n, exps[p]);
        printf("%s", labels[p]);
        for (int i = 0; i < n; i++) {
            printf("%03d%s", arr[i], (i == n - 1) ? "" : " ");
        }
        printf("\n");
    }
}
