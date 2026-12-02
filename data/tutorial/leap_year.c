#include <stdio.h>

// определение високосного года
int main()
{
    int y;
    scanf_s("%d", &y);
    if (y % 4 == 0 && y % 100 != 0 || y % 400 == 0)
        printf("yes" );
    else
        printf("no");
}