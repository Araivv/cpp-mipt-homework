#include <stdio.h>
#include "list_macro.h"

// Создаём два разных списка из одного и того же кода:
// список целых чисел и список вещественных чисел
DEFINE_LIST(int, IntList, "%i")
DEFINE_LIST(double, DoubleList, "%.1f")

int main()
{
    // ----- Тест из задачи 2 для списка int -----
    IntList a = IntList_init(0);
    for (int i = 0; i < 5; ++i)
        IntList_push_back(&a, 10 * (i + 1));
    for (int i = 0; i < 5; ++i)
        IntList_push_front(&a, 100 * (i + 1));
    IntList_print(&a); // 500 400 300 200 100 10 20 30 40 50

    printf("%i\n", IntList_pop_front(&a)); // 500
    printf("%i\n", IntList_pop_back(&a));  // 50
    IntList_print(&a);                     // 400 300 200 100 10 20 30 40

    IntListNode* p = a.head;
    IntList_advance(&p, 3);
    p = IntList_erase(&a, p);
    IntList_print(&a); // 400 300 200 10 20 30 40

    IntList b = IntList_init(0);
    for (int i = 0; i < 3; ++i)
        IntList_push_back(&b, 1000 * (i + 1));
    IntList_splice(&a, p, &b);
    IntList_print(&a); // 400 300 200 1000 2000 3000 10 20 30 40
    IntList_print(&b); // пусто

    // ----- Тот же код для списка double -----
    DoubleList d = DoubleList_init(2);
    DoubleList_push_back(&d, 1.5);
    DoubleList_push_front(&d, 2.5);
    DoubleList_print(&d); // 2.5 0.0 0.0 1.5
    printf("%.1f\n", DoubleList_pop_back(&d)); // 1.5

    IntList_destroy(&a);
    IntList_destroy(&b);
    DoubleList_destroy(&d);
}
