#include <stdio.h>
#include <locale.h>

// сортировка пузырьком
void bubble(int* num, int size)
{

	for (int x = 0; x < size - 1; x++)
	{
		for (int y = (size - 1); y > x; y--)
		{
			if (num[y - 1] > num[y])
			{
				int temp = num[y - 1];
				num[y - 1] = num[y];
				num[y] = temp;
			}
		}
	}
}
int main()
{
	int a[10];
	printf("Input array[10]: \n");
	for (int x = 0; x < 10; x++)
	{
		scanf_s("%d", &a[x]);
	}
	bubble(a, 10);
	for (int x = 0; x < 10; x++)
	{
		printf("%d ", a[x]);
	}
	getchar(); getchar();
	return 0;
}
