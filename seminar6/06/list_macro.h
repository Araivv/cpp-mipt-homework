#ifndef LIST_MACRO_H
#define LIST_MACRO_H

#include <stdio.h>
#include <stdlib.h>

/*
 * Двусвязный список для любого типа.
 *
 * DEFINE_LIST(T, NAME, FMT) генерирует весь код списка для типа T:
 *   T    - тип элементов (int, double, ...)
 *   NAME - имя, на основе которого строятся имена типов и функций
 *   FMT  - строка формата для printf, нужна функции печати (например "%i" или "%.1f")
 *
 * Оператор ## склеивает части имён: например, при NAME = IntList
 * NAME##_push_back превращается в IntList_push_back.
 * Макрос нужно вызывать один раз для каждого типа (в одном .c файле),
 * вызов ставится без точки с запятой.
 * Внутри макроса можно использовать только комментарии вида слеш-звёздочка,
 * потому что строки склеиваются обратной косой чертой.
 */
#define DEFINE_LIST(T, NAME, FMT)                                                  \
                                                                                   \
/* Узел списка: значение типа T и ссылки на соседние узлы */                       \
typedef struct NAME##Node NAME##Node;                                              \
struct NAME##Node                                                                  \
{                                                                                  \
    T value;                                                                       \
    NAME##Node* next;                                                              \
    NAME##Node* prev;                                                              \
};                                                                                 \
                                                                                   \
/* Сам список: первый и последний узлы и количество элементов */                   \
typedef struct NAME NAME;                                                          \
struct NAME                                                                        \
{                                                                                  \
    NAME##Node* head;                                                              \
    NAME##Node* tail;                                                              \
    size_t size;                                                                   \
};                                                                                 \
                                                                                   \
/* Создаёт узел в куче */                                                          \
NAME##Node* NAME##_create_node(T value)                                            \
{                                                                                  \
    NAME##Node* node = malloc(sizeof(NAME##Node));                                 \
    if (node == NULL)                                                              \
    {                                                                              \
        printf("Error: not enough memory\n");                                      \
        exit(1);                                                                   \
    }                                                                              \
    node->value = value;                                                           \
    node->next = NULL;                                                             \
    node->prev = NULL;                                                             \
    return node;                                                                   \
}                                                                                  \
                                                                                   \
/* Добавляет элемент в конец */                                                    \
void NAME##_push_back(NAME* pl, T value)                                           \
{                                                                                  \
    NAME##Node* node = NAME##_create_node(value);                                  \
    node->prev = pl->tail;                                                         \
    if (pl->tail == NULL)                                                          \
        pl->head = node;                                                           \
    else                                                                           \
        pl->tail->next = node;                                                     \
    pl->tail = node;                                                               \
    pl->size++;                                                                    \
}                                                                                  \
                                                                                   \
/* Добавляет элемент в начало */                                                   \
void NAME##_push_front(NAME* pl, T value)                                          \
{                                                                                  \
    NAME##Node* node = NAME##_create_node(value);                                  \
    node->next = pl->head;                                                         \
    if (pl->head == NULL)                                                          \
        pl->tail = node;                                                           \
    else                                                                           \
        pl->head->prev = node;                                                     \
    pl->head = node;                                                               \
    pl->size++;                                                                    \
}                                                                                  \
                                                                                   \
/* Список из n нулевых элементов (T zero = {0} даёт ноль для любого типа) */       \
NAME NAME##_init(size_t n)                                                         \
{                                                                                  \
    NAME list = {NULL, NULL, 0};                                                   \
    T zero = {0};                                                                  \
    for (size_t i = 0; i < n; ++i)                                                 \
        NAME##_push_back(&list, zero);                                             \
    return list;                                                                   \
}                                                                                  \
                                                                                   \
/* Печатает элементы, формат вывода берётся из параметра FMT */                    \
void NAME##_print(const NAME* pl)                                                  \
{                                                                                  \
    for (const NAME##Node* p = pl->head; p != NULL; p = p->next)                   \
        printf(FMT " ", p->value);                                                 \
    printf("\n");                                                                  \
}                                                                                  \
                                                                                   \
/* Удаляет последний элемент и возвращает его */                                   \
T NAME##_pop_back(NAME* pl)                                                        \
{                                                                                  \
    if (pl->size == 0)                                                             \
    {                                                                              \
        printf("Error: pop_back on empty list\n");                                 \
        exit(1);                                                                   \
    }                                                                              \
    NAME##Node* old = pl->tail;                                                    \
    T value = old->value;                                                          \
    pl->tail = old->prev;                                                          \
    if (pl->tail == NULL)                                                          \
        pl->head = NULL;                                                           \
    else                                                                           \
        pl->tail->next = NULL;                                                     \
    free(old);                                                                     \
    pl->size--;                                                                    \
    return value;                                                                  \
}                                                                                  \
                                                                                   \
/* Удаляет первый элемент и возвращает его */                                      \
T NAME##_pop_front(NAME* pl)                                                       \
{                                                                                  \
    if (pl->size == 0)                                                             \
    {                                                                              \
        printf("Error: pop_front on empty list\n");                                \
        exit(1);                                                                   \
    }                                                                              \
    NAME##Node* old = pl->head;                                                    \
    T value = old->value;                                                          \
    pl->head = old->next;                                                          \
    if (pl->head == NULL)                                                          \
        pl->tail = NULL;                                                           \
    else                                                                           \
        pl->head->prev = NULL;                                                     \
    free(old);                                                                     \
    pl->size--;                                                                    \
    return value;                                                                  \
}                                                                                  \
                                                                                   \
/* Удаляет узел p, возвращает следующий за ним узел */                             \
NAME##Node* NAME##_erase(NAME* pl, NAME##Node* p)                                  \
{                                                                                  \
    NAME##Node* next = p->next;                                                    \
    NAME##Node* prev = p->prev;                                                    \
    if (prev == NULL)                                                              \
        pl->head = next;                                                           \
    else                                                                           \
        prev->next = next;                                                         \
    if (next == NULL)                                                              \
        pl->tail = prev;                                                           \
    else                                                                           \
        next->prev = prev;                                                         \
    free(p);                                                                       \
    pl->size--;                                                                    \
    return next;                                                                   \
}                                                                                  \
                                                                                   \
/* Переносит все узлы списка pother в plist перед узлом p (p == NULL: в конец) */  \
void NAME##_splice(NAME* plist, NAME##Node* p, NAME* pother)                       \
{                                                                                  \
    if (pother->size == 0)                                                         \
        return;                                                                    \
    NAME##Node* first = pother->head;                                              \
    NAME##Node* last = pother->tail;                                               \
    NAME##Node* before = (p == NULL) ? plist->tail : p->prev;                      \
    first->prev = before;                                                          \
    if (before == NULL)                                                            \
        plist->head = first;                                                       \
    else                                                                           \
        before->next = first;                                                      \
    last->next = p;                                                                \
    if (p == NULL)                                                                 \
        plist->tail = last;                                                        \
    else                                                                           \
        p->prev = last;                                                            \
    plist->size += pother->size;                                                   \
    pother->head = NULL;                                                           \
    pother->tail = NULL;                                                           \
    pother->size = 0;                                                              \
}                                                                                  \
                                                                                   \
/* Освобождает все узлы и обнуляет поля списка */                                  \
void NAME##_destroy(NAME* pl)                                                      \
{                                                                                  \
    NAME##Node* p = pl->head;                                                      \
    while (p != NULL)                                                              \
    {                                                                              \
        NAME##Node* next = p->next;                                                \
        free(p);                                                                   \
        p = next;                                                                  \
    }                                                                              \
    pl->head = NULL;                                                               \
    pl->tail = NULL;                                                               \
    pl->size = 0;                                                                  \
}                                                                                  \
                                                                                   \
/* Сдвигает указатель на n узлов вперёд (если список кончился, станет NULL) */     \
void NAME##_advance(NAME##Node** pp, size_t n)                                     \
{                                                                                  \
    for (size_t i = 0; i < n && *pp != NULL; ++i)                                  \
        *pp = (*pp)->next;                                                         \
}

#endif
