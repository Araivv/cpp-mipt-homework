#include <stdio.h>
#include "dynarray.h"

int main()
{
    Dynarray a;
    init(&a, 0);
    push_back(&a, 10);
    push_back(&a, 20);
    push_back(&a, 30);
    print(&a); // size = 3, capacity = 5: 10 20 30

    // 1.1 pop_back
    printf("pop_back = %i\n", pop_back(&a)); 
    print(&a);                               

    // 1.2 resize
    resize(&a, 4);
    print(&a); // size = 4, capacity = 5: 10 20 0 0
    resize(&a, 8);
    print(&a); // size = 8, capacity = 8: 10 20 0 0 0 0 0 0
    resize(&a, 3);
    print(&a); // size = 3, capacity = 8: 10 20 0

    // 1.3 shrink_to_fit
    shrink_to_fit(&a);
    print(&a); // size = 3, capacity = 3: 10 20 0

    // 1.4 поверхностная копия
    Dynarray s = shallow_copy(&a);
    s.data[0] = 111;
    print(&a); // size = 3, capacity = 3: 111 20 0

    // 1.5 глубокая копия
    Dynarray d = deep_copy(&a);
    d.data[1] = 222;
    print(&a); // 111 20 0
    print(&d); //capacity = 3: 111 222 0

    destroy(&a);
    destroy(&d);
}
