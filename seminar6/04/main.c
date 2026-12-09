#include <stdio.h>

//gcc -DCOUNT=5 -DREVERSE main.c

int main()
{
#ifndef COUNT
    printf("No count!\n");
#elif COUNT > 100
    printf("Count is too large!\n");
#else
#ifdef REVERSE
    for (int i = COUNT; i >= 1; --i)
        printf("%i ", i);
#else
    for (int i = 1; i <= COUNT; ++i)
        printf("%i ", i);
#endif
    printf("\n");
#endif
}
