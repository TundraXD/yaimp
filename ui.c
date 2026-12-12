#include "taxipark.h"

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
        if (buf[0] == '\0' && *value != INT_MIN) {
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
            size_t len = size - 1;
            if (strlen(tmp) > len) {
                while (len > 0 && ((unsigned char)tmp[len] & 0xC0) == 0x80) {
                    len--;
                }
                tmp[len] = '\0';
            }
            sanitize_field(tmp);
            strcpy(buf, tmp);
            return;
        }
        printf("Поле не может быть пустым.\n");
    }
}

static void save_or_warn(const TaxiPark *park, const char *filename)
{
    if (!park_save(park, filename)) {
        printf("Ошибка: не удалось сохранить файл %s\n", filename);
    }
}

static int choose_car(const TaxiPark *park, size_t *index)
{
    if (park->size == 0) {
        printf("База данных пуста.\n");
        return 0;
    }
    park_print(park);
    int n = INT_MIN;
    if (!prompt_int("Введите номер автомобиля: ", 1, (int)park->size, &n)) {
        return 0;
    }
    *index = (size_t)(n - 1);
    return 1;
}

void menu_show_all(const TaxiPark *park)
{
    park_print(park);
}

void menu_add(TaxiPark *park, const char *filename)
{
    Car c;
    memset(&c, 0, sizeof(c));
    c.year = INT_MIN;
    c.mileage = INT_MIN;
    c.rate = -1;
    prompt_string("Госномер: ", c.plate, PLATE_LEN);
    prompt_string("Модель: ", c.model, MODEL_LEN);
    prompt_string("Водитель: ", c.driver, DRIVER_LEN);
    if (!prompt_int("Год выпуска: ", 1950, 2100, &c.year)) {
        return;
    }
    if (!prompt_int("Пробег, км: ", 0, 10000000, &c.mileage)) {
        return;
    }
    if (!prompt_double("Цена за км: ", 0, &c.rate)) {
        return;
    }
    if (!park_add(park, &c)) {
        printf("Ошибка: не хватает памяти.\n");
        return;
    }
    save_or_warn(park, filename);
    printf("Автомобиль добавлен.\n");
}

void menu_search(const TaxiPark *park)
{
    char model[MODEL_LEN] = "";
    char driver[DRIVER_LEN] = "";
    char buf[64];
    int year_from = 0;
    int year_to = INT_MAX;

    printf("Оставьте поле пустым, чтобы не учитывать его.\n");
    printf("Часть названия модели: ");
    read_line(model, sizeof(model));
    printf("Часть имени водителя: ");
    read_line(driver, sizeof(driver));
    printf("Год выпуска от: ");
    if (read_line(buf, sizeof(buf)) && buf[0]) {
        year_from = atoi(buf);
    }
    printf("Год выпуска до: ");
    if (read_line(buf, sizeof(buf)) && buf[0]) {
        year_to = atoi(buf);
    }

    size_t *found = malloc((park->size ? park->size : 1) * sizeof(size_t));
    if (!found) {
        printf("Ошибка: не хватает памяти.\n");
        return;
    }
    size_t count = park_search(park, model, driver, year_from, year_to, found);
    if (count == 0) {
        printf("Ничего не найдено.\n");
    } else {
        car_print_header();
        for (size_t i = 0; i < count; i++) {
            car_print(&park->items[found[i]], found[i] + 1);
        }
    }
    free(found);
}

void menu_remove(TaxiPark *park, const char *filename)
{
    size_t index;
    if (!choose_car(park, &index)) {
        return;
    }
    park_remove(park, index);
    save_or_warn(park, filename);
    printf("Автомобиль удалён.\n");
}

void menu_edit(TaxiPark *park, const char *filename)
{
    size_t index;
    if (!choose_car(park, &index)) {
        return;
    }
    Car *c = &park->items[index];
    printf("Нажмите Enter, чтобы оставить текущее значение.\n");
    printf("Текущий госномер: %s\n", c->plate);
    prompt_string("Новый госномер: ", c->plate, PLATE_LEN);
    printf("Текущая модель: %s\n", c->model);
    prompt_string("Новая модель: ", c->model, MODEL_LEN);
    printf("Текущий водитель: %s\n", c->driver);
    prompt_string("Новый водитель: ", c->driver, DRIVER_LEN);
    printf("Текущий год: %d\n", c->year);
    prompt_int("Новый год: ", 1950, 2100, &c->year);
    printf("Текущий пробег: %d\n", c->mileage);
    prompt_int("Новый пробег: ", 0, 10000000, &c->mileage);
    printf("Текущая цена за км: %.2f\n", c->rate);
    prompt_double("Новая цена за км: ", 0, &c->rate);
    save_or_warn(park, filename);
    printf("Данные автомобиля изменены.\n");
}

void run_menu(TaxiPark *park, const char *filename)
{
    for (;;) {
        printf("\n1. Вывести все автомобили\n");
        printf("2. Добавить автомобиль\n");
        printf("3. Поиск автомобилей\n");
        printf("4. Редактировать автомобиль\n");
        printf("5. Удалить автомобиль\n");
        printf("0. Выход\n");
        int choice = INT_MIN;
        if (!prompt_int("Введите номер: ", 0, 5, &choice)) {
            return;
        }
        switch (choice) {
        case 1:
            menu_show_all(park);
            break;
        case 2:
            menu_add(park, filename);
            break;
        case 3:
            menu_search(park);
            break;
        case 4:
            menu_edit(park, filename);
            break;
        case 5:
            menu_remove(park, filename);
            break;
        case 0:
            save_or_warn(park, filename);
            return;
        }
    }
}
