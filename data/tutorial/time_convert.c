#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

//1.9 перевод времени в формат часы-минуты-секунды
 int main()
{
    int N = 0;
    scanf_s("%d", &N);
    int S = N % 60;
    int M = N / 60;
    int H = M / 60;
    if (M = 60)
    {
        printf("minutes = 0");
    }
    printf("Hours = %d\n", H);
    printf("Minutes = %d\n", M);
    printf("Seconds = %d\n", S);
} 
