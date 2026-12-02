/*
ИСТОЧНИК:
 * Оригинальный код: https://github.com/o-richard/c-problem-sets/blob/main/area/area.c
 * Лицензия: MIT (https://opensource.org/licenses/MIT)
 * 
 * Изменения, внесенные в рамках данной работы:
 * - Добавлен комментарий с описанием задачи на русском языке
*/

#include<stdio.h>

// вычисление площади фигур (треугольник, круг, прямоугольник)

void main ()
{
    char choice;

    // выбор фигуры
    printf("Select the shape which you wish to calculate the area (A, B or C).HINT: THE VALUES ARE CHARACTER SENSITIVE :\n A. Triangle \n B. Circle \n C. Rectangle \n");
    
    choice = getchar();
    float area;

    switch (choice)
    {
    case 'A':
        {
        
            float height, base;

            printf("Height of triangle: ");
            scanf("%f", &height);

            printf("Base of triangle: ");
            scanf("%f", &base);

            area = 0.5 * height * base;
            printf("The area of the triangle is %.4f square units.", area);
            break;
        }
    
    case 'B':
        {
            
            float radius;

            printf("Radius of circle: ");
            scanf("%f", &radius);

            area = 3.142 * radius * radius;
            printf("The area of the circle is %.4f square units.", area);
            break;
        }

    case 'C':
        {
            
            float length, width;

            printf("Length of rectangle: ");
            scanf("%f", &length);

            printf("Width of rectangle: ");
            scanf("%f", &width);

            area = length * width;
            printf("The area of the rectangle is %.4f square units.", area);
            break;
        }

    default:
        printf("Your choice is not among the present options.");
        break;
    }
}