#include "list.h"
#include <stdio.h>
#include <stdlib.h>

static Node* create_node(int value)
{
    Node* node = malloc(sizeof(Node));
    if (node == NULL)
    {
        printf("Error: not enough memory\n");
        exit(1);
    }
    node->value = value;
    node->next = NULL;
    node->prev = NULL;
    return node;
}

// ===== 2.1 init =====
List init(size_t n)
{
    List list = {NULL, NULL, 0};
    for (size_t i = 0; i < n; ++i)
        push_back(&list, 0);
    return list;
}

// ===== 2.2 print =====
void print(const List* pl)
{
    for (const Node* p = pl->head; p != NULL; p = p->next)
        printf("%i ", p->value);
    printf("\n");
}

// ===== 2.3 push_back =====
void push_back(List* pl, int value)
{
    Node* node = create_node(value);
    node->prev = pl->tail;
    if (pl->tail == NULL)
        pl->head = node;       
    else
        pl->tail->next = node;  
    pl->tail = node;
    pl->size++;
}

// ===== 2.4 pop_back =====
int pop_back(List* pl)
{
    if (pl->size == 0)
    {
        printf("Error: pop_back on empty list\n");
        exit(1);
    }
    Node* old = pl->tail;
    int value = old->value;

    pl->tail = old->prev;
    if (pl->tail == NULL)
        pl->head = NULL;        
    else
        pl->tail->next = NULL; 

    free(old);
    pl->size--;
    return value;
}

// ===== 2.5 push_front =====
void push_front(List* pl, int value)
{
    Node* node = create_node(value);
    node->next = pl->head;
    if (pl->head == NULL)
        pl->tail = node;        
    else
        pl->head->prev = node;
    pl->head = node;
    pl->size++;
}

// ===== 2.6 pop_front =====
int pop_front(List* pl)
{
    if (pl->size == 0)
    {
        printf("Error: pop_front on empty list\n");
        exit(1);
    }
    Node* old = pl->head;
    int value = old->value;

    pl->head = old->next;
    if (pl->head == NULL)
        pl->tail = NULL;
    else
        pl->head->prev = NULL;

    free(old);
    pl->size--;
    return value;
}

// ===== 2.7 erase =====
Node* erase(List* pl, Node* p)
{
    Node* next = p->next;
    Node* prev = p->prev;

    if (prev == NULL)
        pl->head = next; 
    else
        prev->next = next;

    if (next == NULL)
        pl->tail = prev; 
    else
        next->prev = prev;

    free(p);
    pl->size--;
    return next;
}

// ===== 2.8 splice =====
// Переносит все узлы списка pother в plist перед узлом p. Узлы не копируются:
// мы только перенастраиваем указатели, поэтому операция работает за O(1).
// Если p == NULL, элементы добавляются в конец списка.
void splice(List* plist, Node* p, List* pother)
{
    if (pother->size == 0)
        return;

    Node* first = pother->head; // первый переносимый узел
    Node* last = pother->tail;  // последний переносимый узел
    Node* before = (p == NULL) ? plist->tail : p->prev; // узел, после которого вставляем

    first->prev = before;
    if (before == NULL)
        plist->head = first;
    else
        before->next = first;

    last->next = p;
    if (p == NULL)
        plist->tail = last;
    else
        p->prev = last;

    plist->size += pother->size;

    pother->head = NULL;
    pother->tail = NULL;
    pother->size = 0;
}

// ===== 2.9 destroy =====
// Освобождает все узлы (следующий запоминаем до free) и обнуляет поля списка.
void destroy(List* pl)
{
    Node* p = pl->head;
    while (p != NULL)
    {
        Node* next = p->next;
        free(p);
        p = next;
    }
    pl->head = NULL;
    pl->tail = NULL;
    pl->size = 0;
}

// ===== 2.10 advance =====
// Сдвигает указатель вперёд на n узлов. Принимает адрес указателя (Node**),
// чтобы изменить сам указатель в вызывающей функции. Если список закончился
// раньше, указатель станет NULL.
void advance(Node** pp, size_t n)
{
    for (size_t i = 0; i < n && *pp != NULL; ++i)
        *pp = (*pp)->next;
}
