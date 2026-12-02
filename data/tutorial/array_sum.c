#include <stdio.h>

// сложение всех элементов массива
void main()
{
    // количество элементов в массиве
    int n; 
    // сумма элементов
    int x; 
    int y;
    int z;
    printf("input amount of elements: ", n);
    scanf_s("%d", &n);
    printf("input elements: \n");
    for (x = 0, y = 0; y<n; y++)
    {
        printf("z[%d] =", y);
        scanf_s("%d", &z[&y]);
        x+=z[&y];
            }
    printf("%d", x);


}