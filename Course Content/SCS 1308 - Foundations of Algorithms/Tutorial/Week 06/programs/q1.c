#include <stdio.h>
#include <stdbool.h>

void bubbleSort(int arr[], int n)
{
	for (int i = 0; i < n - 1; i++)
	{
		bool swapped = false;
		for (int j = 0; j < n - i - 1; j++)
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
}

int main()
{
	int arr[] = {1, -4, 43, 4, 65, 0, 32, 56, 1, 23, -5, -23, 4, 15, -20};
	int n = sizeof(arr) / sizeof(arr[0]);
	for (int i = 0; i < n; i++) printf("%d ", arr[i]);
	printf("\n");
	bubbleSort(arr, n);
	for (int i = 0; i < n; i++) printf("%d ", arr[i]);
	printf("\n");
}
