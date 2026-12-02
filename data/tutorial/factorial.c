
#include <stdio.h>
#include <stdlib.h>


//  вычисление факториала 

int main()
{
    int x;
    scanf_s("%d", &x);
    int k;
    k = x;
    do {
        k--;
        x = x*k;
    }
    while (k>1);
    printf("%d", x);
} 
























