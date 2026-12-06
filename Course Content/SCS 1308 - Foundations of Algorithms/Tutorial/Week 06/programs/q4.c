#include <stdio.h>
#include <stdbool.h>

void insertionSort(int arr[], int n)
{
	for (int i = 1; i < n; i++)
	{
		int key = arr[i];
		int j = i - 1;

		while (j >= 0 && key < arr[j])
		{
			arr[j + 1] = arr[j];
			j--;
		}
		arr[j + 1] = key;

		for (int k = 0; k < n; k++) printf("%d ", arr[k]);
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
	insertionSort(arr, n);
}
