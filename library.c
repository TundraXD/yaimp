#include "library.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void library_init(Library *lib)
{
    lib->items = NULL;
    lib->size = 0;
    lib->capacity = 0;
}

void library_free(Library *lib)
{
    free(lib->items);
    library_init(lib);
}

static int ensure_capacity(Library *lib)
{
    if (lib->size < lib->capacity) {
        return 1;
    }
    size_t new_capacity = lib->capacity ? lib->capacity * 2 : 4;
    Book *tmp = realloc(lib->items, new_capacity * sizeof(Book));
    if (!tmp) {
        return 0;
    }
    lib->items = tmp;
    lib->capacity = new_capacity;
    return 1;
}

int library_add(Library *lib, const Book *book)
{
    if (!ensure_capacity(lib)) {
        return 0;
    }
    lib->items[lib->size++] = *book;
    return 1;
}

int library_remove(Library *lib, size_t index)
{
    if (index >= lib->size) {
        return 0;
    }
    memmove(&lib->items[index], &lib->items[index + 1],
            (lib->size - index - 1) * sizeof(Book));
    lib->size--;
    return 1;
}

int library_load(Library *lib, const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f) {
        return 0;
    }
    char line[LINE_LEN];
    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        Book b;
        if (sscanf(line, "%127[^|]|%95[^|]|%d|%lf|%d",
                   b.title, b.author, &b.year, &b.price, &b.copies) != 5) {
            continue;
        }
        if (!library_add(lib, &b)) {
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    return 1;
}

int library_save(const Library *lib, const char *filename)
{
    FILE *f = fopen(filename, "w");
    if (!f) {
        return 0;
    }
    for (size_t i = 0; i < lib->size; i++) {
        const Book *b = &lib->items[i];
        fprintf(f, "%s|%s|%d|%.2f|%d\n", b->title, b->author, b->year, b->price, b->copies);
    }
    fclose(f);
    return 1;
}

size_t library_search(const Library *lib, const char *title_part, const char *author_part,
                      int year_from, int year_to, size_t *found)
{
    size_t count = 0;
    for (size_t i = 0; i < lib->size; i++) {
        const Book *b = &lib->items[i];
        if (title_part[0] && !strstr(b->title, title_part)) {
            continue;
        }
        if (author_part[0] && !strstr(b->author, author_part)) {
            continue;
        }
        if (b->year < year_from || b->year > year_to) {
            continue;
        }
        found[count++] = i;
    }
    return count;
}

void book_print_header(void)
{
    printf("%-4s %-32s %-24s %-6s %-10s %-6s\n", "№", "Название", "Автор", "Год", "Цена", "Экз.");
}

void book_print(const Book *book, size_t number)
{
    printf("%-4zu %-32s %-24s %-6d %-10.2f %-6d\n",
           number, book->title, book->author, book->year, book->price, book->copies);
}

void library_print(const Library *lib)
{
    if (lib->size == 0) {
        printf("База данных пуста.\n");
        return;
    }
    book_print_header();
    for (size_t i = 0; i < lib->size; i++) {
        book_print(&lib->items[i], i + 1);
    }
}
