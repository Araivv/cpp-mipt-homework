#include <stdio.h>

//gcc -DDOG main.c
int main()
{
#ifdef DOG
    printf("Dog!\n");
#else
    printf("No dog!\n");
#endif
}
