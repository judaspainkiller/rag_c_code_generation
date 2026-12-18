/*
ИСТОЧНИК:
 * Оригинальный код: https://github.com/mit-pdos/xv6-riscv/blob/riscv/kernel/fcntl.h
 * Лицензия: MIT (https://opensource.org/licenses/MIT)
 * Авторы: Frans Kaashoek, Robert Morris, Russ Cox, Massachusetts Institute of Technology
 * Изменения, внесенные в рамках данной работы:
 * - Добавлен комментарий с описанием задачи на русском языке
*/

/*
флаги для системного вызова open
Что означают флаги
Флаг	Значение	Смысл
O_RDONLY	0x000	только чтение
O_WRONLY	0x001	только запись
O_RDWR	0x002	и чтение, и запись
O_CREATE	0x200	создать файл, если его нет
O_TRUNC	0x400	если файл существует, обрезать его до нулевой длины
*/

#define O_RDONLY 0x000
#define O_WRONLY 0x001
#define O_RDWR   0x002
#define O_CREATE 0x200
#define O_TRUNC  0x400