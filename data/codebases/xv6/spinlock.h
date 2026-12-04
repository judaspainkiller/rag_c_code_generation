/*
ИСТОЧНИК:
 * Оригинальный код: https://github.com/mit-pdos/xv6-riscv/blob/riscv/kernel/spinlock.h
 * Лицензия: MIT (https://opensource.org/licenses/MIT)
 * Авторы: Frans Kaashoek, Robert Morris, Russ Cox, Massachusetts Institute of Technology
 * Изменения, внесенные в рамках данной работы:
 * - Добавлен комментарий с описанием задачи на русском языке
*/

/*
Спинлок (spinlock) это замок взаимного исключения: 
пока один участник «держит» его, остальные не могут войти в защищаемый им участок кода.

Зачем он нужен в ядре

В xv6 несколько процессорных ядер (harts) выполняют код ядра одновременно, 
и все они работают с общими структурами: списком буферов, таблицей процессов, 
списком свободных страниц и так далее. 
Без защиты возникает гонка (race condition).
*/

// Mutual exclusion lock.
struct spinlock {
  uint locked; // Is the lock held?

  // For debugging:
  char *name;      // Name of lock.
  struct cpu *cpu; // The cpu holding the lock.
};