#include <stdio.h>
#include <stdbool.h>

void bubbleSort(int arr[], int n)
{
	int swaps = 0;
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
				swaps++;
			}
		}
		if (!swapped) break;
	}

	printf("Swaps: %d\n", swaps);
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

	bubbleSort(arr, n);
	for (int i = 0; i < n; i++) printf("%d ", arr[i]);
	printf("\n");
}
