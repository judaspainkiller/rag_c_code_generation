#include <stdio.h>
#include "complex.h"
#include <stdlib.h>

//2. Вычисление среднего балла для массива студентов

struct st
{
    char name[20];
    // переменная означает средний балл
    int x; 
};

main()
{
    struct st arr[15], *a;
    int sum, i, n;
    float average;
    printf("amount of students: ");
    scanf("%d",&n);
    sum = 0;
    for (i=0, a=arr; i< n; i++, a++)
     {
        printf("%d student: ", i+1);
        scanf("%s",a->name);
        printf("score: ");
        scanf("%d",&(a->x));
        sum += a->x;
    }
    average = sum / n;
    printf("average score: %.0f\n", average);
}

