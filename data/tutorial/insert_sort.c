#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

// сортировка вставкой 

int Mas[20], Mas2[20];

int main(void)
{
	setlocale(LC_ALL, "Rus");
	int dest, src, min, num;

	printf("�������� ������:\n");
	for (src = 0; src < 20; src++)
		printf("%3i ", Mas[src] = rand() % 20);


	for (dest = 0; dest < 20; dest++)
	{
		min = 21;
		num = 0;

		for (src = 0; src < 20; src++)
			if (Mas[src] < min)
			{
				min = Mas[src];
				num = src;
			}

		Mas2[dest] = min;

		Mas[num] = 21;
	}

	printf("\n��������������� ������:\n");
	for (dest = 0; dest < 20; dest++)
		printf("%3i ", Mas2[dest]);
	printf("\n");
}