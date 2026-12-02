#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// калькулятор
int main()
{
    float a,b;
    char x='+';
    while (x != '0') {
      printf("Sign: ");
      scanf("%c%*c", &x);
      if (x == '0') { break; }
      if (x == '+' || x == '-'
      || x == '*' || x == '/') {
         printf("a=");
         scanf("%f%*c", &a);
         printf("b=");
         scanf("%f%*c", &b);
         switch (x) {
            case '+':
               printf("%.2f\n", a+b);
               break;
            case '-':
               printf("%.2f\n", a-b);
               break;
            case '*':
               printf("%.2f\n", a*b);
               break;
            case '/':
               if (b != 0) printf("%.2f\n", a/b);
               else printf("division on zero!\n");
         }
      }
      else printf("wrong sign of operation\n");
   }
}
