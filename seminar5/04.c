#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* copy_string(const char* s)
{
    char* result = malloc(strlen(s) + 1);
    strcpy(result, s);
    return result;
}

char** get_test_strings()
{
    char** p = malloc(4 * sizeof(char*)); 
    p[0] = copy_string("Cat");
    p[1] = copy_string("Mouse");
    p[2] = copy_string("Elephant");
    p[3] = NULL;
    return p;
}

void print_strings(const char** string_array)
{
    for (size_t i = 0; string_array[i] != NULL; ++i)
        printf("%s\n", string_array[i]);
}

size_t* get_sizes(const char** string_array)
{
    size_t n = 0;
    while (string_array[n] != NULL)
        ++n;

    size_t* sizes = malloc(n * sizeof(size_t));
    for (size_t i = 0; i < n; ++i)
        sizes[i] = strlen(string_array[i]);
    return sizes;
}

char** load_lines(const char* filename)
{
    FILE* f = fopen(filename, "r");

    size_t n = 0;
    int c;
    int last = '\n';
    while ((c = fgetc(f)) != EOF)
    {
        if (c == '\n')
            ++n;
        last = c;
    }
    if (last != '\n') 
        ++n;

    char** lines = malloc((n + 1) * sizeof(char*));

    fseek(f, 0, SEEK_SET);

    size_t* sizes = malloc(n * sizeof(size_t));
    size_t length = 0;
    size_t i = 0;
    while ((c = fgetc(f)) != EOF)
    {
        if (c == '\n')
        {
            sizes[i] = length;
            ++i;
            length = 0;
        }
        else
        {
            ++length;
        }
    }
    if (i < n) 
        sizes[i] = length;

    for (i = 0; i < n; ++i)
        lines[i] = malloc(sizes[i] + 1);
    lines[n] = NULL;

    fseek(f, 0, SEEK_SET);

    for (i = 0; i < n; ++i)
    {
        for (size_t j = 0; j < sizes[i]; ++j)
            lines[i][j] = fgetc(f);
        lines[i][sizes[i]] = '\0';
        fgetc(f); 
    }

    free(sizes);
    fclose(f);
    return lines;
}

void destroy_strings(char*** p_array)
{
    char** array = *p_array;
    for (size_t i = 0; array[i] != NULL; ++i)
        free(array[i]);
    free(array);
    *p_array = NULL;
}

void sort_strings(char** words)
{
    size_t n = 0;
    while (words[n] != NULL)
        ++n;

    for (size_t j = 0; j < n; ++j)
    {
        size_t min_index = j;
        for (size_t i = j + 1; i < n; ++i)
        {
            if (strcmp(words[i], words[min_index]) < 0)
                min_index = i;
        }
        char* temp = words[j];
        words[j] = words[min_index];
        words[min_index] = temp;
    }
}

int main(int argc, char** argv)
{
    if (argc != 3)
        return 1;

    char** lines = load_lines(argv[1]);
    if (lines == NULL)
        return 1;

    sort_strings(lines);

    FILE* out = fopen(argv[2], "w");
    if (out == NULL)
    {
        destroy_strings(&lines);
        return 1;
    }
    for (size_t i = 0; lines[i] != NULL; ++i)
        fprintf(out, "%s\n", lines[i]);

    fclose(out);
    destroy_strings(&lines);
}