#ifndef LOG_H
#define LOG_H

#include <stdio.h>

// Функциональный макрос LOG(message) выводит в stderr строку:
//   [DEBUG] файл: строка: сообщение
// __FILE__ и __LINE__ это предопределённые макросы: препроцессор подставляет
// имя текущего файла и номер строки, на которой написан вызов LOG.
// Логирование работает только если при компиляции задан макрос DEBUG (-DDEBUG).
// Без него LOG превращается в пустое выражение и в программе его вообще нет.
#ifdef DEBUG
#define LOG(message) fprintf(stderr, "[DEBUG] %s: %d: %s\n", __FILE__, __LINE__, message)
#else
#define LOG(message) ((void)0)
#endif

#endif
