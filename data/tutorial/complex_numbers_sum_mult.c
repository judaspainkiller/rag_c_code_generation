#include <stdio.h>
#include "complex.h"
#include <stdlib.h>

//1. Сложение и умножение комплексных чисел

struct Num
{float x, y;};
main() {
    struct Num a, b, sum, mult;
    printf("Number A\n");
    printf("   real part: "); scanf("%f",&a.x); 
    printf("   imaginary part: "); scanf("%f",&a.y); 
    printf("Number B\n");
    printf("   real part: "); scanf("%f",&b.x); 
    printf("   imaginary part: "); scanf("%f",&b.y);

    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    mult.x = a.x * b.x - a.y * b.y;
    mult.y = a.y * b.x + a.x * b.y;
    printf("Addition:   %.2f+%.2fj\n", sum.x,sum.y); 
    printf("Multiplication: %.2f+%.2fj\n", mult.x,mult.y); 
}


