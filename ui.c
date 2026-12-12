#include "library.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int read_line(char *buf, size_t size)
{
    if (!fgets(buf, (int)size, stdin)) {
        return 0;
    }
    size_t len = strcspn(buf, "\n");
    if (buf[len] == '\0') {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    buf[len] = '\0';
    return 1;
}

void sanitize_field(char *s)
{
    for (; *s; s++) {
        if (*s == '|') {
            *s = ' ';
        }
    }
}

int prompt_int(const char *text, int min, int max, int *value)
{
    char buf[64];
    for (;;) {
        printf("%s", text);
        if (!read_line(buf, sizeof(buf))) {
            return 0;
        }
        if (buf[0] == '\0' && value && *value != INT_MIN) {
            return 1;
        }
        char *end;
        long v = strtol(buf, &end, 10);
        if (end != buf && *end == '\0' && v >= min && v <= max) {
            *value = (int)v;
            return 1;
        }
        printf("Некорректный ввод. Допустимо от %d до %d.\n", min, max);
    }
}

int prompt_double(const char *text, double min, double *value)
{
    char buf[64];
    for (;;) {
        printf("%s", text);
        if (!read_line(buf, sizeof(buf))) {
            return 0;
        }
        if (buf[0] == '\0' && *value >= 0) {
            return 1;
        }
        char *end;
        double v = strtod(buf, &end);
        if (end != buf && *end == '\0' && v >= min) {
            *value = v;
            return 1;
        }
        printf("Некорректный ввод. Число должно быть не меньше %.2f.\n", min);
    }
}

void prompt_string(const char *text, char *buf, size_t size)
{
    char tmp[LINE_LEN];
    for (;;) {
        printf("%s", text);
        if (!read_line(tmp, sizeof(tmp))) {
            return;
        }
        if (tmp[0] == '\0' && buf[0] != '\0') {
            return;
        }
        if (tmp[0] != '\0') {
            tmp[size - 1] = '\0';
            sanitize_field(tmp);
            strcpy(buf, tmp);
            return;
        }
        printf("Поле не может быть пустым.\n");
    }
}

static void save_or_warn(const Library *lib, const char *filename)
{
    if (!library_save(lib, filename)) {
        printf("Ошибка: не удалось сохранить файл %s\n", filename);
    }
}

static int choose_book(const Library *lib, size_t *index)
{
    if (lib->size == 0) {
        printf("База данных пуста.\n");
        return 0;
    }
    library_print(lib);
    int n = INT_MIN;
    if (!prompt_int("Введите номер книги: ", 1, (int)lib->size, &n)) {
        return 0;
    }
    *index = (size_t)(n - 1);
    return 1;
}

void menu_show_all(const Library *lib)
{
    library_print(lib);
}

void menu_add(Library *lib, const char *filename)
{
    Book b;
    memset(&b, 0, sizeof(b));
    b.year = INT_MIN;
    b.price = -1;
    b.copies = INT_MIN;
    prompt_string("Название: ", b.title, TITLE_LEN);
    prompt_string("Автор: ", b.author, AUTHOR_LEN);
    if (!prompt_int("Год издания: ", 1, 2100, &b.year)) {
        return;
    }
    if (!prompt_double("Цена: ", 0, &b.price)) {
        return;
    }
    if (!prompt_int("Количество экземпляров: ", 0, 1000000, &b.copies)) {
        return;
    }
    if (!library_add(lib, &b)) {
        printf("Ошибка: не хватает памяти.\n");
        return;
    }
    save_or_warn(lib, filename);
    printf("Книга добавлена.\n");
}

void menu_search(const Library *lib)
{
    char title[TITLE_LEN] = "";
    char author[AUTHOR_LEN] = "";
    char buf[64];
    int year_from = 0;
    int year_to = INT_MAX;

    printf("Оставьте поле пустым, чтобы не учитывать его.\n");
    printf("Часть названия: ");
    read_line(title, sizeof(title));
    printf("Часть имени автора: ");
    read_line(author, sizeof(author));
    printf("Год издания от: ");
    if (read_line(buf, sizeof(buf)) && buf[0]) {
        year_from = atoi(buf);
    }
    printf("Год издания до: ");
    if (read_line(buf, sizeof(buf)) && buf[0]) {
        year_to = atoi(buf);
    }

    size_t *found = malloc((lib->size ? lib->size : 1) * sizeof(size_t));
    if (!found) {
        printf("Ошибка: не хватает памяти.\n");
        return;
    }
    size_t count = library_search(lib, title, author, year_from, year_to, found);
    if (count == 0) {
        printf("Ничего не найдено.\n");
    } else {
        book_print_header();
        for (size_t i = 0; i < count; i++) {
            book_print(&lib->items[found[i]], found[i] + 1);
        }
    }
    free(found);
}

void menu_remove(Library *lib, const char *filename)
{
    size_t index;
    if (!choose_book(lib, &index)) {
        return;
    }
    library_remove(lib, index);
    save_or_warn(lib, filename);
    printf("Книга удалена.\n");
}

void menu_edit(Library *lib, const char *filename)
{
    size_t index;
    if (!choose_book(lib, &index)) {
        return;
    }
    Book *b = &lib->items[index];
    printf("Нажмите Enter, чтобы оставить текущее значение.\n");
    printf("Текущее название: %s\n", b->title);
    prompt_string("Новое название: ", b->title, TITLE_LEN);
    printf("Текущий автор: %s\n", b->author);
    prompt_string("Новый автор: ", b->author, AUTHOR_LEN);
    printf("Текущий год: %d\n", b->year);
    prompt_int("Новый год: ", 1, 2100, &b->year);
    printf("Текущая цена: %.2f\n", b->price);
    prompt_double("Новая цена: ", 0, &b->price);
    printf("Текущее количество: %d\n", b->copies);
    prompt_int("Новое количество: ", 0, 1000000, &b->copies);
    save_or_warn(lib, filename);
    printf("Книга изменена.\n");
}

void run_menu(Library *lib, const char *filename)
{
    for (;;) {
        printf("\n1. Вывести все книги\n");
        printf("2. Добавить книгу\n");
        printf("3. Поиск книг\n");
        printf("4. Редактировать книгу\n");
        printf("5. Удалить книгу\n");
        printf("0. Выход\n");
        int choice = 0;
        if (!prompt_int("Введите номер: ", 0, 5, &choice)) {
            return;
        }
        switch (choice) {
        case 1:
            menu_show_all(lib);
            break;
        case 2:
            menu_add(lib, filename);
            break;
        case 3:
            menu_search(lib);
            break;
        case 4:
            menu_edit(lib, filename);
            break;
        case 5:
            menu_remove(lib, filename);
            break;
        case 0:
            save_or_warn(lib, filename);
            return;
        }
    }
}
