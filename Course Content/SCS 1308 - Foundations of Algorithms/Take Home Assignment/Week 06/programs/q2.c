#include <stdio.h>

void insertionSort(int arr[], int size)
{
	for (int i = 1; i < size; i++)
	{
		int temp = arr[i];
		int j = i - 1;

		while (j >= 0 && arr[j] > temp)
		{
			arr[j + 1] = arr[j];
			j--;
		}
		arr[j + 1] = temp;
	}
	printf("\nSorted book IDs: ");
	for (int i = 0; i < size; i++) printf("%d ", arr[i]);
	printf("\n");
}

int main()
{
	int size = 7;
	int arr[size];
	for (int i = 0; i < size; i++)
	{
		scanf("%d", &arr[i]);
	}
	insertionSort(arr, size);
}
