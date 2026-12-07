#include <stdio.h>
#include <stdlib.h>

void merge(int arr[], int left, int mid, int right)
{
	int leftSize = mid - left + 1;
	int rightSize = right - mid;

	int* leftSub = (int*)malloc(leftSize * sizeof(int));
	int* rightSub = (int*)malloc(rightSize * sizeof(int));

	for (int i = 0; i < leftSize; i++) leftSub[i] = arr[left + i];
	for (int j = 0; j < rightSize; j++) rightSub[j] = arr[mid + 1 + j];

	int i = 0, j = 0, k = left;
	while (i < leftSize && j < rightSize)
	{
		if (leftSub[i] <= rightSub[j]) arr[k++] = leftSub[i++];
		else arr[k++] = rightSub[j++];
	}

	while (i < leftSize) arr[k++] = leftSub[i++];
	while (j < rightSize) arr[k++] = rightSub[j++];

	free(leftSub);
	free(rightSub);
}

void mergeSort(int arr[], int left, int right)
{
	if (left >= right) return;

	int mid = left + ((right - left) / 2);
	mergeSort(arr, left, mid);
	mergeSort(arr, mid + 1, right);
	merge(arr, left, mid, right);
	
}

int main()
{
	int size = 8;
	int arr[size];
	for (int i = 0; i < size; i++)
	{
		scanf("%d", &arr[i]);
	}
	mergeSort(arr, 0, size - 1);
	
	printf("\nSorted marks: ");
	for (int i = 0; i < size; i++) printf("%d ", arr[i]);
	printf("\n");
}


