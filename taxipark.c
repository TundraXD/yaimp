#include "taxipark.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void park_init(TaxiPark *park)
{
    park->items = NULL;
    park->size = 0;
    park->capacity = 0;
}

void park_free(TaxiPark *park)
{
    free(park->items);
    park_init(park);
}

static int ensure_capacity(TaxiPark *park)
{
    if (park->size < park->capacity) {
        return 1;
    }
    size_t new_capacity = park->capacity ? park->capacity * 2 : 4;
    Car *tmp = realloc(park->items, new_capacity * sizeof(Car));
    if (!tmp) {
        return 0;
    }
    park->items = tmp;
    park->capacity = new_capacity;
    return 1;
}

int park_add(TaxiPark *park, const Car *car)
{
    if (!ensure_capacity(park)) {
        return 0;
    }
    park->items[park->size++] = *car;
    return 1;
}

int park_remove(TaxiPark *park, size_t index)
{
    if (index >= park->size) {
        return 0;
    }
    memmove(&park->items[index], &park->items[index + 1],
            (park->size - index - 1) * sizeof(Car));
    park->size--;
    return 1;
}

int park_load(TaxiPark *park, const char *filename)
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
        Car c;
        if (sscanf(line, "%15[^|]|%63[^|]|%63[^|]|%d|%d|%lf",
                   c.plate, c.model, c.driver, &c.year, &c.mileage, &c.rate) != 6) {
            continue;
        }
        if (!park_add(park, &c)) {
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    return 1;
}

int park_save(const TaxiPark *park, const char *filename)
{
    FILE *f = fopen(filename, "w");
    if (!f) {
        return 0;
    }
    for (size_t i = 0; i < park->size; i++) {
        const Car *c = &park->items[i];
        fprintf(f, "%s|%s|%s|%d|%d|%.2f\n", c->plate, c->model, c->driver,
                c->year, c->mileage, c->rate);
    }
    fclose(f);
    return 1;
}

size_t park_search(const TaxiPark *park, const char *model_part, const char *driver_part,
                   int year_from, int year_to, size_t *found)
{
    size_t count = 0;
    for (size_t i = 0; i < park->size; i++) {
        const Car *c = &park->items[i];
        if (model_part[0] && !strstr(c->model, model_part)) {
            continue;
        }
        if (driver_part[0] && !strstr(c->driver, driver_part)) {
            continue;
        }
        if (c->year < year_from || c->year > year_to) {
            continue;
        }
        found[count++] = i;
    }
    return count;
}

static void print_padded(const char *s, int width)
{
    int n = 0;
    for (const char *p = s; *p; p++) {
        if (((unsigned char)*p & 0xC0) != 0x80) {
            n++;
        }
    }
    fputs(s, stdout);
    for (; n < width; n++) {
        putchar(' ');
    }
    putchar(' ');
}

void car_print_header(void)
{
    print_padded("№", 4);
    print_padded("Госномер", 10);
    print_padded("Модель", 20);
    print_padded("Водитель", 24);
    print_padded("Год", 6);
    print_padded("Пробег, км", 11);
    print_padded("Цена/км", 8);
    putchar('\n');
}

void car_print(const Car *car, size_t number)
{
    char buf[32];
    snprintf(buf, sizeof(buf), "%zu", number);
    print_padded(buf, 4);
    print_padded(car->plate, 10);
    print_padded(car->model, 20);
    print_padded(car->driver, 24);
    snprintf(buf, sizeof(buf), "%d", car->year);
    print_padded(buf, 6);
    snprintf(buf, sizeof(buf), "%d", car->mileage);
    print_padded(buf, 11);
    snprintf(buf, sizeof(buf), "%.2f", car->rate);
    print_padded(buf, 8);
    putchar('\n');
}

void park_print(const TaxiPark *park)
{
    if (park->size == 0) {
        printf("База данных пуста.\n");
        return;
    }
    car_print_header();
    for (size_t i = 0; i < park->size; i++) {
        car_print(&park->items[i], i + 1);
    }
}
