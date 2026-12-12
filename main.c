#include "taxipark.h"

#include <stdio.h>

#define DB_FILE "cars.txt"

int main(void)
{
    TaxiPark park;
    park_init(&park);

    if (!park_load(&park, DB_FILE)) {
        printf("Файл %s не найден или не прочитан, начата пустая база.\n", DB_FILE);
    }

    run_menu(&park, DB_FILE);

    park_free(&park);
    return 0;
}
