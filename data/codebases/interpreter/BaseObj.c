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
 * ИСТОЧНИК: https://github.com/pikasTech/PikaPython/blob/master/src/BaseObj.c
 * ЛИЦЕНЗИЯ: MIT (https://opensource.org/licenses/MIT)
 * СТАТУС: Репозиторий архивирован (read-only), код зафиксирован.
 * 
 * Изменения: Добавлены комментарии на русском языке
*/ 

/*
что делает файл: 
описывает базовый класс BaseObj, от которого строится иерархия классов, в том числе C-модулей.
*/  
#include "BaseObj.h"
#include "PikaObj.h"
#include "TinyObj.h"
#include "dataMemory.h"
#include "dataString.h"
#include "dataStrs.h"

extern const NativeProperty TinyObjNativeProp;
const NativeProperty BaseObjNativeProp = {.super = &TinyObjNativeProp,
                                          .methodGroup = NULL,
                                          .methodGroupCount = 0};

/*
NativeProperty можно считать «паспортом» класса, который заменяет таблицу методов в C. В нём три поля:

super — указатель на «паспорт» родителя. Здесь родитель — TinyObj, чьё описание определено в другом файле (отсюда extern). Так на чистом C реализовано наследование: если метод не найден в самом классе, поиск идёт вверх по цепочке super.
methodGroup и methodGroupCount — список собственных методов класса. У BaseObj они пустые (NULL и 0), то есть он не добавляет новых методов и просто наследует всё от TinyObj

*/   

// конструктор
PikaObj* New_BaseObj(Args* args) {
    PikaObj* self = New_TinyObj(args);
    return self;
}