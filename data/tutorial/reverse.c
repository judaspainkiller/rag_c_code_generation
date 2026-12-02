/*
ИСТОЧНИК:
 * Оригинальный код: https://github.com/o-richard/c-problem-sets/blob/main/reverse/reverse.c
 * Лицензия: MIT (https://opensource.org/licenses/MIT)
 * 
 * Изменения, внесенные в рамках данной работы:
 * - Добавлен комментарий с описанием задачи на русском языке
*/

// разворот строки чисел и вычисление произведения этих чисел

#include<stdio.h>


void main ()
{
    int number;

    printf("This program will print in reverse order the numbers preceding the given input number and calculate the product of the numbers.\n\n");
    printf("Enter the number: ");
    scanf("%d", &number);

    // Store the counter
    int counter = number;

    int i = 0;

    int product = 1;

    while (counter > 0)
    {
        int j = i;
        
        while (j >= 0)
        {
           
            int current_number = counter + j;
            printf("%d\t", current_number);
            j--;    
        }
        
        
        product *= counter;
        printf("\nThe current product is %d. \n", product);

        counter--;

        i++;
    }
}