/*
ИСТОЧНИК:
 * Оригинальный код: https://github.com/mjcheetham/tinyos/blob/main/src/isr.h
 * Лицензия: MIT (https://opensource.org/licenses/MIT)
 * 
 * Изменения, внесенные в рамках данной работы:
 * - Добавлен комментарий с описанием задачи на русском языке
*/

// словарь, на который опираются 3 файла:
/*
descriptor_tables.c (использует IRQ* при регистрации векторов и isr0..31/irq0..15 из соседнего заголовка), 
isr.c (реализует диспетчеризацию через registers_t и isr_t) 
и io.c (драйвер клавиатуры, принимающий registers_t и регистрирующийся через interrupt_register
*/
// определяет константы номеров IRQ, 
// структуру, описывающую состояние процессора на момент прерывания, и тип функции-обработчика
#pragma once
#include "types.h"

#define IRQ0  32
#define IRQ1  33
#define IRQ2  34
#define IRQ3  35
#define IRQ4  36
#define IRQ5  37
#define IRQ6  38
#define IRQ7  39
#define IRQ8  40
#define IRQ9  41
#define IRQ10 42
#define IRQ11 43
#define IRQ12 44
#define IRQ13 45
#define IRQ14 46
#define IRQ15 47

typedef struct
{
	uint32_t ds; // data segment selector
	uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax; // pushed by pusha
	uint32_t int_no, err_code; // interrupt number and error code (if applicable)
	uint32_t eip, cs, eflags, useresp, ss; // pushed by the processor automatically (on iret)
} registers_t;

typedef void (*isr_t)(registers_t);

void interrupt_register(uint8_t n, isr_t handler);
void interrupt_enable();
void interrupt_disable();