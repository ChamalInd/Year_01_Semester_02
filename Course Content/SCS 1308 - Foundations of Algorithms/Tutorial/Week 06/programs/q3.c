#include <stdio.h>

void insertionSort(int arr[], int n)
{
	for (int i = 1; i < n; i++)
	{
		int key = arr[i];
		int j = i - 1;

		while (j >= 0 && key > arr[j])
		{
			arr[j + 1] = arr[j];
			j--;
		}
		arr[j + 1] = key;
	}
}

int main()
{
	int arr[] = {1, -4, 43, 4, 65, 0, 32, 56, 1, 23, -5, -23, 4, 15, -20};
	int n = sizeof(arr) / sizeof(arr[0]);
	for (int i = 0; i < n; i++) printf("%d ", arr[i]);
	printf("\n");
	insertionSort(arr, n);
	for (int i = 0; i < n; i++) printf("%d ", arr[i]);
	printf("\n");
}
