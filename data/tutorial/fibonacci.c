/*
ИСТОЧНИК:
 * Оригинальный код: https://github.com/o-richard/c-problem-sets/blob/main/fibonnacci/fibonnacci.c
 * Лицензия: MIT (https://opensource.org/licenses/MIT)
 * 
 * Изменения, внесенные в рамках данной работы:
 * - Добавлен комментарий с описанием задачи на русском языке
*/

#include<stdio.h>

// последовательность фибоначчи
void fibonnacci(int user_input, int term_1, int term_2, int next_term);

void main()
{
    int number=0;

    printf("The program that calculates the fibonnacci sequence of a given number.\n\n");

    // проверка на четное число
    do
    {
        printf("Enter a positive number: ");
        scanf("%d", &number);
    } while (number < 0);
    
    int term_1=0, term_2=1;

    printf("\nThe fibonnacci sequence.\n");

    // если введенное число равно 0
    if (number == 0)
    {
        printf("  %d  ", term_1);
    }
    // если введенное число равно 1
    else if (number == 1)
    {
        printf("  %d    %d  ", term_1, term_2);
    }
    
    else
    {
        printf("  %d    %d  ", term_1, term_2);

        int next_term = term_1 + term_2;

        fibonnacci(number, term_1, term_2, next_term);   
    }
}

void fibonnacci(int user_input, int term_1, int term_2, int next_term)
{
    if (next_term > user_input)
    {
        return;
    }

    printf("  %d  ", next_term);

    term_1 = term_2;
    term_2 = next_term;

    next_term = term_1 + term_2;

    fibonnacci(user_input, term_1, term_2, next_term);
}