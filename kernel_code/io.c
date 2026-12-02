/*
ИСТОЧНИК:
 * Оригинальный код: https://github.com/mjcheetham/tinyos/blob/main/src/io.c
 * Лицензия: MIT (https://opensource.org/licenses/MIT)
 * 
 * Изменения, внесенные в рамках данной работы:
 * - Добавлен комментарий с описанием задачи на русском языке
*/

#include "io.h"
#include "isr.h"
#include "monitor.h"
#include "scancodes.h"
#include "system.h"
#include "types.h"

// драйвер клавиатуры (обработчик прерывания IRQ1)

#define KB_DATA_PORT 0x60

static void  kb_isr(registers_t);
static uint8_t kb_read_scancode(void);
static char  kb_translate_scancode(uint8_t);

// диспетчеризация: 
/*
низкоуровневая асм-заглушка ловит прерывание, 
сохраняет регистры и зовёт общий C-диспетчер, 
а тот уже смотрит в таблицу и вызывает конкретный обработчик — клавиатурный, таймерный и т.д. 
Это удобнее, чем жёстко прописывать конкретную функцию под каждый IRQ прямо в descriptor_tables.c.
*/
void kb_init(void)
{
	monitor_write("Initialising keyboard... ");

	interrupt_register(IRQ1, &kb_isr);

	monitor_color_set(MONCOLOR_GREEN, MONCOLOR_BLACK);
	monitor_writeline("OK");
	monitor_color_reset();
}

// обработчик
// вызывается при каждом прерывании клавиатуры 
static void kb_isr(registers_t registers)
{
	UNUSED_VAR(registers);

	uint8_t sc = kb_read_scancode();
	char c = kb_translate_scancode(sc);
	monitor_put(c);
}

static uint8_t kb_read_scancode(void)
{
	return inb(KB_DATA_PORT);
}

// перевод в символ 
static char kb_translate_scancode(uint8_t sc)
{
	// TODO: translate to Unicode (UTF-7) character
	return scancodes_down[sc];
}