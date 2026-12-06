#include <stdio.h>

void shellSort(int arr[], int n)
{
	for (int gap = n / 2; gap > 0; gap /= 2)
	{
		for (int i = gap; i < n; i++)
		{
			int temp = arr[i];
			int j;
			for (j = i; j >= gap && arr[j - gap] > temp; j -= gap)
			{
				arr[j] = arr[j - gap];
			}
			arr[j] = temp;
		}
	}
}

int main()
{
	int arr[] = {1, -4, 43, 4, 65, 0, 32, 56, 1, 23, -5, -23, 4, 15, -20};
	int n = sizeof(arr) / sizeof(arr[0]);
	for (int i = 0; i < n; i++) printf("%d ", arr[i]);
	printf("\n");
	shellSort(arr, n);
	for (int i = 0; i < n; i++) printf("%d ", arr[i]);
	printf("\n");
}
