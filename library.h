#ifndef LIBRARY_H
#define LIBRARY_H

#include <stddef.h>

#define TITLE_LEN 128
#define AUTHOR_LEN 96
#define LINE_LEN 512

typedef struct {
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int year;
    double price;
    int copies;
} Book;

typedef struct {
    Book *items;
    size_t size;
    size_t capacity;
} Library;

void library_init(Library *lib);
void library_free(Library *lib);
int library_add(Library *lib, const Book *book);
int library_remove(Library *lib, size_t index);
int library_load(Library *lib, const char *filename);
int library_save(const Library *lib, const char *filename);
size_t library_search(const Library *lib, const char *title_part, const char *author_part,
                      int year_from, int year_to, size_t *found);

void book_print_header(void);
void book_print(const Book *book, size_t number);
void library_print(const Library *lib);

int read_line(char *buf, size_t size);
int prompt_int(const char *text, int min, int max, int *value);
int prompt_double(const char *text, double min, double *value);
void prompt_string(const char *text, char *buf, size_t size);
void sanitize_field(char *s);

void menu_show_all(const Library *lib);
void menu_add(Library *lib, const char *filename);
void menu_search(const Library *lib);
void menu_remove(Library *lib, const char *filename);
void menu_edit(Library *lib, const char *filename);
void run_menu(Library *lib, const char *filename);

#endif
