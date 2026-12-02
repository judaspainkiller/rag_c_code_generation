#include <stdio.h>

/* 4.7 сумма нечетных чисел массива */
 void main()
{
    int n; /*количество элементов в массиве*/
    int x; /*сумма элементов*/
    int y;
    int z;
    printf("input amount of elements: ", n);
    scanf_s("%d", &n);
    printf("input elements: \n");
    for (x = 0, y = 0; y<n; y++)
    {
        printf("z[%d] =", y);
        scanf_s("%d", &z[&y]);
        if (z[&y]%2 != 0)
            x+=z[&y];
            }
    printf("%d", x);
} 
