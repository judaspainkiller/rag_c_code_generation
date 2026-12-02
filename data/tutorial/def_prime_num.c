#include <stdio.h>
#include <stdlib.h>

// определение простого числа
int main()
{
    int z;
    scanf_s("%d", &z);
    int x = 1;
    if (z>1)
    {
        for (int x = 2; x<z; x++)
            if (z%x == 0)
            printf("false"); /*true - число простое, false - не простое*/
       printf("true");
    }
    else
       printf("false");
}