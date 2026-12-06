#include <stdio.h>

void selectionSort(int arr[], int n)
{
	int swaps = 0;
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
			swaps++;
			printf("Swap index %d with %d\n", i, min_idx);
		}
	}
	printf("Total Swaps: %d\n", swaps);
}

int main()
{
	int n;
	scanf("%d", &n);
	int arr[n];

	for (int i = 0; i < n; i++)
	{
		int num;
		scanf("%d", &num);
		arr[i] = num;
	}
	printf("\n");
	selectionSort(arr, n);
	for (int i = 0; i < n; i++) printf("%d ", arr[i]);
	printf("\n");
}
