#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// чтение числа из файла
int main()
{
    int x;

    FILE*F=fopen("fi1e.1.txt", "r");
    fscanf_s(F,"%d", &x);
   printf("%d", x);
   fclose(F);

}