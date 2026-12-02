#include <stdio.h>
#include <stdlib.h>
#include <string.h>



//считать массив из файла

void main()
{
    int x, y, z, j;
    printf("input amount of numbers (x<10):"); 
    scanf_s("%d", &x);
   FILE*F=fopen("file.txt.txt", "r");
   for (y = 0; z<x; z++)
   {
       fscanf_s(F, "%d", &j);
       printf("%d\n", j);
   }
   fclose(F);
}

