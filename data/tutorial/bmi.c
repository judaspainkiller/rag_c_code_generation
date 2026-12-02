/*
ИСТОЧНИК:
 * Оригинальный код: https://github.com/o-richard/c-problem-sets/blob/main/area/area.c
 * Лицензия: MIT (https://opensource.org/licenses/MIT)
 * 
 * Изменения, внесенные в рамках данной работы:
 * - Добавлен комментарий с описанием задачи на русском языке
*/

// вычисление ИМТ человека (индекс массы тела)

#include<stdio.h>

void main ()
{
    // рост человека в метрах
    float height;
    // вес человека в кг
    float weight;
    // вычисленный рост
    float calculated_height;
    // имт
    float bmi;

    printf("To calculate your BMI, input your weight and height\n");

    printf("Weight (In kilograms): ");
    scanf("%f", &weight);
    
    printf("Height (In metres): ");
    scanf("%f", &height);

    
    calculated_height = height * height;
    
    bmi = weight / calculated_height;

    
    printf("Your weight is %.2f kilograms.\nYour height is %.2f metres.\nYour BMI is %.1f\n", weight, height, bmi);
}