#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* concat(const char* a, const char* b)
{
    char* result = malloc(strlen(a) + strlen(b) + 1); // +1 под нулевой символ
    strcpy(result, a);
    strcat(result, b);
    return result;
}

int main()
{
    char* s = concat("Hello, ", "world!");
    free(s);
}
