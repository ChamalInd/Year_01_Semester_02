#include <stdio.h>

void shellSort(int arr[], int size)
{
	for (int gap = size / 2; gap > 0; gap /= 2)
	{
		for (int i = gap; i < size; i++)
		{
			int temp = arr[i];
			int j = i - gap;

			while (j >= 0 && arr[j] > temp)
			{
				arr[j + gap] = arr[j];
				j -= gap;
			}
			arr[j + gap] = temp;
		}
	}
	printf("\nSorted delivery times: ");
	for (int i = 0; i < size; i++) printf("%d ", arr[i]);
	printf("\n");
}

int main()
{
	int size = 9;
	int arr[size];
	for (int i = 0; i < size; i++)
	{
		scanf("%d", &arr[i]);
	}
	shellSort(arr, size);
}
