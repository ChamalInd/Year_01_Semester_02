#include <stdio.h>
#include <stdlib.h>

int maxNumber(int arr[], int size)
{
	int max = arr[0];
	for (int i = 1; i < size; i++)
	{
		if (max < arr[i]) max = arr[i];
	}
	return max;
}

void countingSort(int arr[], int size, int exp)
{
	int* output = (int*)malloc(size * sizeof(int));
	int counts[10] = {0};

	for (int i = 0; i < size; i++)
	{
		counts[(arr[i] / exp) % 10]++;
	}

	for (int i = 1; i < 10; i++)
	{
		counts[i] += counts[i - 1];
	}

	for (int i = size - 1; i >= 0; i--)
	{
	  	int index = --counts[(arr[i] / exp) % 10]; 
		output[index] = arr[i];
	}

	for (int i = 0; i < size; i++)
	{
		arr[i] = output[i];
	}

	free(output);

}

void radixSort(int arr[], int size)
{
	int max = maxNumber(arr, size);

	for (int exp = 1; (max / exp) > 0; exp *= 10)
	{
		countingSort(arr, size, exp);
	}

	printf("\nSorted order numbers: ");
	for (int i = 0; i < size; i++) printf("%d ", arr[i]);
	printf("\n");
}

int main()
{
	int size = 8;
	int arr[size];
	for (int i = 0; i < size; i++)
	{
		scanf("%d", &arr[i]);
	}
	radixSort(arr, size);
}
