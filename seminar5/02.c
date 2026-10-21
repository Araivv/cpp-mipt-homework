#include <stdio.h>
#include <stdlib.h>

float* get_geometric_progression(float a, float r, int n)
{
    float* p = malloc(n * sizeof(float));
    float value = a;
    for (int i = 0; i < n; ++i)
    {
        p[i] = value;
        value *= r;
    }
    return p;
}

int main()
{
    float* p = get_geometric_progression(1, 3, 10);
    for (int i = 0; i < 10; ++i)
        printf("%.0f ", p[i]);
    printf("\n");
    free(p);
}
