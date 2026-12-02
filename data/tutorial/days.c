/*
ИСТОЧНИК:
 * Оригинальный код: https://github.com/o-richard/c-problem-sets/blob/main/days/days.c
 * Лицензия: MIT (https://opensource.org/licenses/MIT)
 * 
 * Изменения, внесенные в рамках данной работы:
 * - Добавлен комментарий с описанием задачи на русском языке
*/

// вывод дня недели по введеному числу

#include<stdio.h>

void main ()
{
    
    int day_number;

    printf("Enter the any value from 1 to 7 to get the name of the day: ");
    scanf("%i", &day_number);

    // особенность: первый день недели это воскресение
    switch (day_number)
    {
    case 1:
        printf("Sunday\n");
        break;
    case 2:
        printf("Monday\n");
        break;
    case 3:
        printf("Tuesday\n");
        break;
    case 4:
        printf("Wednesday\n");
        break;
    case 5:
        printf("Thursday\n");
        break;
    case 6:
        printf("Friday\n");
        break;
    case 7:
        printf("Saturday\n");
        break;
    default:
        printf("\nYour value was not in the specified range( 1 to 7).\n");
        break;
    }
}