#include <stdio.h>
#include <stdlib.h>

// делители числа N
int main()
{
    int N;
    scanf_s("%d", &N);
    int x = 0;
    do {
        x++;
        if (N%x == 0)
            printf("%d\n", x);
    }
    while (x<N);
}