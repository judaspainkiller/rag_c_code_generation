#include <stdio.h>
#include <stdlib.h>

// вывод четных чисел до N

int main()
{
      int A;
    scanf_s("%d", &A);
    int N = 0;

    do {
        N++;
        if (N%2 == 0)
            printf("%d\n", N);
    }
    while (A > N);
}