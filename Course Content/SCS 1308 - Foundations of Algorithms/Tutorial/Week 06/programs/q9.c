#include <stdio.h>
#include <stdlib.h>

void merge(int arr[], int l, int m, int r)
{
	int n1 = m - l + 1;
	int n2 = r - m;

	int *L = (int*) malloc(n1 * sizeof(int));
	int *R = (int*) malloc(n2 * sizeof(int));

	for (int i = 0; i < n1; i++) L[i] = arr[l + i];
	for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

	int i = 0, j = 0, k = l;
	while (i < n1 && j < n2)
	{
		if (L[i] <= R[j]) arr[k++] = L[i++];
		else arr[k++] = R[j++];
	}

	while (i < n1) arr[k++] = L[i++];
	while (j < n2) arr[k++] = R[j++];

	free(L);
	free(R);
}

void mergeSort(int arr[], int l, int r)
{
	int m = l + ((r - l) / 2);
	if (l < r)
	{
		mergeSort(arr, l , m);
		mergeSort(arr, m + 1, r);
	}
	merge(arr, l, m, r);
}

int main()
{
	int arr[] = {1, -4, 43, 4, 65, 0, 32, 56, 1, 23, -5, -23, 4, 15, -20};
	int r = sizeof(arr) / sizeof(arr[0]);
	int l = 0;
	for (int i = 0; i < r; i++) printf("%d ", arr[i]);
	printf("\n");
	mergeSort(arr, l, r);
	for (int i = 0; i < r; i++) printf("%d ", arr[i]);
	printf("\n");
}
