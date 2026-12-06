#include <stdio.h>

void selectionSort(int arr[], int n)
{
	for (int i = 0; i < n - 1; i++)
	{
		int min_idx = i;
		for (int j = i + 1; j < n; j++)
		{
			if (arr[j] < arr[min_idx]) min_idx = j;
		}

		if (min_idx != i)
		{
			int temp = arr[min_idx];
			arr[min_idx] = arr[i];
			arr[i] = temp;
		}
	}
}

int main()
{
	int arr[] = {1, -4, 43, 4, 65, 0, 32, 56, 1, 23, -5, -23, 4, 15, -20};
	int n = sizeof(arr) / sizeof(arr[0]);
	for (int i = 0; i < n; i++) printf("%d ", arr[i]);
	printf("\n");
	selectionSort(arr, n);
	for (int i = 0; i < n; i++) printf("%d ", arr[i]);
	printf("\n");
}
