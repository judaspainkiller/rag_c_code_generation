
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>


// 6.3 сортировка выбором

#define N 10


int main()
{
	int a[N];
	int x, y, z, b;
	for (x = 0; x < N; x++)
	{
		a[x] = rand() % 100;
		printf("%3d", a[x]);
	}
	printf("\n");

	z = N - 1;
	while (z > 0)
	{
		y = 0;
		for (x = 1; x <= z; x++)
			if (a[x] > a[y]) y = x;
		b = a[y];
		a[y] = a[z];
		a[z] = b;
		z -= 1;
	}

	for (x = 0; x < N; x++)
	{
		printf("%3d", a[x]);
	}
	printf("\n");
} 


