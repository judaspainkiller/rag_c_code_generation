/*
 * ИСТОЧНИК: https://github.com/AllAlgorithms/c/blob/master/algorithms/bit-manipulation/josephus.c
 * ЛИЦЕНЗИЯ: MIT (https://opensource.org/licenses/MIT)
 * СТАТУС: Репозиторий архивирован (read-only), код зафиксирован.
 * 
 * Изменения: Добавлены комментарии на русском языке
 */

/*
Код решает задачу Иосифа Флавеля (Josephus problem) в её классическом варианте с шагом 2.

Суть задачи: 
N человек стоят по кругу, нумерация с 1. Каждый второй выбывает (убирают 2, 4, 6, ...), счёт продолжается по кругу, пока не останется один. 
Функция возвращает номер того, кто выживет.

решение через битовые операции

Ответ можно получить как циклический сдвиг двоичной записи n влево на 1 бит: 
старшая единица переносится в конец. Для 10 = 1010 получаем 0101 = 5. 
Код делает то же самое, только разбито на шаги.
*/

/* the josephus problem can be solved by finding the greatest
 * power of two less or equals than n, subtracting this power
 * from n, multipling it by two and increment by one
 */
unsigned josephus(unsigned n)
{
	/* no acceptable solution to n equals zero */
	if (n == 0) 
		return 0;
	
	/* finding the greatest power of two less than n */
	unsigned mask = 1u << (sizeof(unsigned) * 8 - 1);
	while ((n & mask) == 0)
		mask >>= 1;

	n  ^= mask;    /* subtracting this power from n */ 
	n <<= 1;       /* multiplying by 2 */ 
	n++;           /* incrementing by one */

	return n;
}