#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct book
{
    char title[50];
    int pages;
    float price;
};
typedef struct book Book;


// a. size_t
void part_a()
{
    size_t* p = malloc(sizeof(size_t));
    *p = 123;
    printf("a: %zu\n", *p);
    free(p);
}

// b. 
void part_b()
{
    char* p = malloc(strlen("Elephant") + 1); // +1 под нулевой символ
    strcpy(p, "Elephant");
    printf("b: %s\n", p);
    free(p);
}

// c. 
void part_c()
{
    char** p = malloc(sizeof(char*));
    *p = malloc(strlen("Cats and Dogs") + 1);
    strcpy(*p, "Cats and Dogs");
    printf("c: %s\n", *p);
    free(*p); 
    free(p);  
}

// d. 
void part_d()
{
    Book* p = malloc(sizeof(Book));
    strcpy(p->title, "Don Quixote");
    p->pages = 1000;
    p->price = 750.0f;
    printf("d: ");
    free(p);
}

// e. 
void part_e()
{
    Book a = {"Don Quixote", 1000, 750.0f};
    Book** p = malloc(sizeof(Book*));
    *p = &a;
    free(p); 
}

// f. 
void part_f()
{
    Book** p = malloc(sizeof(Book*));
    *p = malloc(sizeof(Book));
    strcpy((*p)->title, "Don Quixote");
    (*p)->pages = 1000;
    (*p)->price = 750.0f;
    free(*p); 
    free(p);  
}

// g. 
void part_g()
{
    Book* p = malloc(3 * sizeof(Book));
    strcpy(p[0].title, "Don Quixote");
    p[0].pages = 1000;
    p[0].price = 750.0f;
    strcpy(p[1].title, "Oblomov");
    p[1].pages = 400;
    p[1].price = 250.0f;
    strcpy(p[2].title, "The Odyssey");
    p[2].pages = 500;
    p[2].price = 500.0f;
    free(p);
}

// h-i
//
//
//
//

struct book2
{
    char* title;
    int pages;
    float price;
};
typedef struct book2 Book2;

// h. 
void part_h()
{
    Book2* p = malloc(sizeof(Book2));
    p->title = malloc(strlen("Don Quixote") + 1);
    strcpy(p->title, "Don Quixote");
    p->pages = 1000;
    p->price = 750.0f;
    free(p->title); 
    free(p);        
}

// i. 
struct library
{
    Book2* books;
    int number_of_books;
};
typedef struct library Library;

void library_create(Library* lib, int n)
{
    lib->books = calloc(n, sizeof(Book2));
    lib->number_of_books = n;
}

void library_set(Library lib, int i, const char* title, int pages, float price)
{
    Book2* b = &lib.books[i];
    free(b->title);
    b->title = malloc(strlen(title) + 1);
    strcpy(b->title, title);
    b->pages = pages;
    b->price = price;
}

Book2* library_get(Library lib, int i)
{
    return &lib.books[i];
}

void library_print(Library lib)
{
    for (int i = 0; i < lib.number_of_books; ++i)
        print_book2(&lib.books[i]);
}

void library_destroy(Library* lib)
{
    for (int i = 0; i < lib->number_of_books; ++i)
        free(lib->books[i].title);
    free(lib->books);
    lib->books = NULL;
    lib->number_of_books = 0;
}

int main()
{
    part_a();
    part_b();
    part_c();
    part_d();
    part_e();
    part_f();
    part_g();
    part_h();

    Library a;
    library_create(&a, 3);
    library_set(a, 0, "Don Quixote", 1000, 750.0);
    library_set(a, 1, "Oblomov", 400, 250.0);
    library_set(a, 2, "The Odyssey", 500, 500.0);
    library_print(a);
    print_book2(library_get(a, 1));
    library_destroy(&a);
}
