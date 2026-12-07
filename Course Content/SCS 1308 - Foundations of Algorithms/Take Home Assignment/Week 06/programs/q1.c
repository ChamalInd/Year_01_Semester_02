#include <stdio.h>
#include <stdbool.h>

void bubbleSort(int arr[], int size)
{
	for (int i = 0; i < size - 1; i++)
	{
		bool swapped = false;
		for (int j = 0; j < size - i - 1; j++)
		{
			if (arr[j] > arr[j + 1])
			{
				int temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
				swapped = true;
			}
		}
		if (!swapped) break;
	}
	printf("\nSorted marks: ");
	for (int i = 0; i < size; i++) printf("%d ", arr[i]);
	printf("\n");
}

int main()
{
	int size = 6;
	int arr[size];
	for (int i = 0; i < size; i++)
	{
		scanf("%d", &arr[i]);
	}
	bubbleSort(arr, size);
}
