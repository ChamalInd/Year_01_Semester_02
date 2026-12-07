#include <stdio.h>
#include <stdlib.h>

void countingSort(int arr[], int size)
{
	int* output = (int*)malloc(size * sizeof(int));
	int counts[100] = {0};

	for (int i = 0; i < size; i++)
	{
		counts[arr[i]]++;
	}

	for (int i = 1; i < 10; i++) counts[i] += counts[i - 1];

	for (int i = size - 1; i >= 0; i--)
	{
	  	int index = --counts[arr[i]]; 
		output[index] = arr[i];
	}

	for (int i = 0; i < size; i++) arr[i] = output[i];

	free(output);

	printf("\nSorted order numbers: ");
	for (int i = 0; i < size; i++) printf("%d ", arr[i]);
	printf("\n");
}

int main()
{
	int size = 10;
	int arr[size];
	for (int i = 0; i < size; i++)
	{
		scanf("%d", &arr[i]);
	}
	countingSort(arr, size);
}
