#include <stdio.h>
#include <stdlib.h>

// вывод чисел с 1 по N
int main ()
{
    int A;
    scanf_s("%d", &A);
    int N = 0;

    do {
        N++;
        printf("%d\n", N);
    }
    while (A > N);




}