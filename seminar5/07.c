#include <stdio.h>

// Считает, сколько элементов массива удовлетворяют предикату
size_t count_if(const int* a, size_t n, int (*pred)(int))
{
    size_t count = 0;
    for (size_t i = 0; i < n; ++i)
    {
        if (pred(a[i]))
            ++count;
    }
    return count;
}

// отрицательное ли число
int is_negative(int x)
{
    return x < 0;
}

// чётное ли число
int is_even(int x)
{
    return x % 2 == 0;
}

// квадрат ли целого числа
int is_square(int x)
{
    if (x < 0)
        return 0;
    for (int i = 0; i * i <= x; ++i)
    {
        if (i * i == x)
            return 1;
    }
    return 0;
}

int main()
{
    int a[] = {89, 81, 28, 52, 44, 16, -64, 49, 52, -79};

    printf("%zu\n", count_if(a, 10, is_negative)); // 2
    printf("%zu\n", count_if(a, 10, is_even));     // 6
    printf("%zu\n", count_if(a, 10, is_square));   // 3
}
