/*
 * This file is part of the PikaPython project.
 * http://github.com/pikastech/pikapython
 *
 * MIT License
 *
 * Copyright (c) 2021 lyon liang6516@outlook.com
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the "Software"),
 * to deal in the Software without restriction, including without limitation
 * the rights to use, copy, modify, merge, publish, distribute, sublicense,
 * and/or sell copies of the Software, and to permit persons to whom the
 * Software is furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
 * DEALINGS IN THE SOFTWARE.
 */

/*
 * ИСТОЧНИК: https://github.com/pikasTech/PikaPython/blob/master/src/BaseObj.h
 * ЛИЦЕНЗИЯ: MIT (https://opensource.org/licenses/MIT)
 * СТАТУС: Репозиторий архивирован (read-only), код зафиксирован.
 * 
 * Изменения: Добавлены комментарии на русском языке
*/

// зачем нужен файл:
// описывает, что из BaseObj.c доступно другим файлам проекта

#ifdef __cplusplus
extern "C" {
#endif

// защита от повторного включения
/*
т.н. include guard. 
Если несколько файлов подключают BaseObj.h (напрямую или через другие заголовки), 
его содержимое попадёт в компиляцию только один раз. 
Иначе компилятор ругался бы на повторные объявления.
*/ 

#ifndef _PikaObj_baseObj__H
#define _PikaObj_baseObj__H
#include "PikaObj.h"
#include "PikaVM.h"
#include "TinyObj.h"
#include "dataMemory.h"

// объявления функций
/*
New_BaseObj — конструктор, тело которого мы видели в BaseObj.c. 
Благодаря этому объявлению другие файлы могут создавать объекты BaseObj.
Baseobj_print — функция, похожая на метод print для этого класса.
*/ 
PikaObj* New_BaseObj(Args* args);
void Baseobj_print(PikaObj* self, Args* args);

#endif

// совместимость с c++
#ifdef __cplusplus
}
#endif