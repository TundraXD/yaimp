#ifndef TAXIPARK_H
#define TAXIPARK_H

#include <stddef.h>

#define PLATE_LEN 16
#define MODEL_LEN 64
#define DRIVER_LEN 64
#define LINE_LEN 512

typedef struct {
    char plate[PLATE_LEN];
    char model[MODEL_LEN];
    char driver[DRIVER_LEN];
    int year;
    int mileage;
    double rate;
} Car;

typedef struct {
    Car *items;
    size_t size;
    size_t capacity;
} TaxiPark;

void park_init(TaxiPark *park);
void park_free(TaxiPark *park);
int park_add(TaxiPark *park, const Car *car);
int park_remove(TaxiPark *park, size_t index);
int park_load(TaxiPark *park, const char *filename);
int park_save(const TaxiPark *park, const char *filename);
size_t park_search(const TaxiPark *park, const char *model_part, const char *driver_part,
                   int year_from, int year_to, size_t *found);

void car_print_header(void);
void car_print(const Car *car, size_t number);
void park_print(const TaxiPark *park);

int read_line(char *buf, size_t size);
int prompt_int(const char *text, int min, int max, int *value);
int prompt_double(const char *text, double min, double *value);
void prompt_string(const char *text, char *buf, size_t size);
void sanitize_field(char *s);

void menu_show_all(const TaxiPark *park);
void menu_add(TaxiPark *park, const char *filename);
void menu_search(const TaxiPark *park);
void menu_remove(TaxiPark *park, const char *filename);
void menu_edit(TaxiPark *park, const char *filename);
void run_menu(TaxiPark *park, const char *filename);

#endif
