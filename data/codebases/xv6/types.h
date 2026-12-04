/*
ИСТОЧНИК:
 * Оригинальный код: https://github.com/mit-pdos/xv6-riscv/blob/riscv/kernel/types.h
 * Лицензия: MIT (https://opensource.org/licenses/MIT)
 * Авторы: Frans Kaashoek, Robert Morris, Russ Cox, Massachusetts Institute of Technology
 * Изменения, внесенные в рамках данной работы:
 * - Добавлен комментарий с описанием задачи на русском языке
*/

// определяет краткость и читаемость имен 
// гарантирует размер типа в битах

typedef unsigned int uint;
typedef unsigned short ushort;
typedef unsigned char uchar;

typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned int uint32;
typedef unsigned long uint64;

typedef uint64 pde_t;