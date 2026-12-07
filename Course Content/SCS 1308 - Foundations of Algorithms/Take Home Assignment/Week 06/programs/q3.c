#include <stdio.h>

void selectionSort(int arr[], int size)
{
	for (int i = 0; i < size - 1; i++)
	{
		int min_idx = i;
		int min = arr[min_idx];
		for (int j = i + 1; j < size; j++)
		{
			if (min > arr[j]) 
			{
				min = arr[j];
				min_idx = j;
			}
		}

		if (min_idx != i)
		{
			int temp = arr[i];
			arr[i] = arr[min_idx];
			arr[min_idx] = temp;
		}
	}
	printf("\nSorted prices: ");
	for (int i = 0; i < size; i++) printf("%d ", arr[i]);
	printf("\n");
}

int main()
{
	int size = 8;
	int arr[size];
	for (int i = 0; i < size; i++)
	{
		scanf("%d", &arr[i]);
	}
	selectionSort(arr, size);
}
