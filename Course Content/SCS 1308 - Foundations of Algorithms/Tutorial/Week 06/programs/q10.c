#include <stdio.h>
#include <stdlib.h>

void merge(int arr1[], int n1, int arr2[], int n2)
{
	int* arr = (int*)malloc((n1 + n2) * sizeof(int));
	int k = 0, i = 0, j = 0;
	while (i < n1 && j < n2)
	{
		if (arr1[i] <= arr2[j]) arr[k++] = arr1[i++];
		else arr[k++] = arr2[j++];
	}

	while (i < n1) arr[k++] = arr1[i++];
	while (j < n2) arr[k++] = arr2[j++];

	for (int l = 0; l < n1 + n2; l++) printf("%d ", arr[l]);
	printf("\n");
	free(arr);
}

int main()
{
	int n1;
	scanf("%d", &n1);
	int arr1[n1];

	for (int i = 0; i < n1; i++)
	{
		scanf("%d", &arr1[i]);
	}

	int n2;
	scanf("%d", &n2);
	int arr2[n2];

	for (int i = 0; i < n2; i++)
	{
		scanf("%d", &arr2[i]);
	}
	merge(arr1, n1, arr2, n2);
}
