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
		printf("Gap %d: ", gap);
		for (int i = 0; i < n; i++) printf("%d ", arr[i]);
		printf("\n");
	}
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
	shellSort(arr, n);
}
