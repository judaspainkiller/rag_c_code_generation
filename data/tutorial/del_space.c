#include <stdio.h>

// удаление лишних пробелов

int main()
{
    _Bool bFlag = 1;
	char text[101];
	int x, y, z;
	printf("input string: \n");
	fgets(text, 101, stdin);
	for (x = 0; text[x] != '\0'; x++)
	{
		if (text[x] == ' ')
		{
			for (y = 0; text[x + y] != '\0' && bFlag; y++)
			{
				if (text[x + y] != ' ')
					bFlag = 0;
			}
			if (1 < y)
			{
				for (z = x + 1; text[z + y - 2] != '\0'; k++)
					text[z] = text[z + y - 2];
				text[z] = '\0';
			}
			bFlag = 1;
		}
	}
	printf("string: %s", text);
	return 0;
}