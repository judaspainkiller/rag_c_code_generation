#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// прочитать n чисел из файла
void main()
{
    int x, y, z;
    printf("input amount of numbers (x<=10):");
    scanf_s("%d", &x);
    FILE*F=fopen("3.file.txt", "r");
    while (y<x)
    {
        fscanf_s(F,"%d", &z);
        printf("%d\n", z);
        y++;
    }
    fclose(F);
}