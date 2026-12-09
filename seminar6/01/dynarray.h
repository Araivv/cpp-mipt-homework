#pragma once
#include <stddef.h>

void* ecmalloc(size_t n);

struct dynarray 
{
    int* data;
    size_t size;
    size_t capacity;
};
typedef struct dynarray Dynarray;


void clean(Dynarray* pd);
void init(Dynarray* pd, size_t initial_size);
void reserve(Dynarray* pd, size_t new_capacity);
void push_back(Dynarray* pd, int x);
int  get(const Dynarray* pd, size_t index);
void set(Dynarray* pd, size_t index, int value);
void print(const Dynarray* pd);
void destroy(Dynarray* pd);

int  pop_back(Dynarray* pd);                  // 1.1
void resize(Dynarray* pd, size_t new_size);   // 1.2
void shrink_to_fit(Dynarray* pd);             // 1.3
Dynarray shallow_copy(Dynarray* pd);          // 1.4
Dynarray deep_copy(const Dynarray* pd);       // 1.5
