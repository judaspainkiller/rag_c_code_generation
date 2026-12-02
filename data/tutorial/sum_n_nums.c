#include <stdio.h>
#include <stdlib.h>

// сложение N чисел
int main()
{
    int N; 
    int k; 
    int z; 
    scanf_s("%d", &N);
    scanf_s("%d", &k);
    scanf_s("%d",&z);
    int Sum;
    Sum = k;
    int x = 0;
   do {
    k++;
    Sum = Sum + k;
    x++;
   }
   while (x != N, k != z);

    printf("%d", Sum);
}