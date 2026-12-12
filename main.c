#include "library.h"

#include <stdio.h>

#define DB_FILE "books.txt"

int main(void)
{
    Library lib;
    library_init(&lib);

    if (!library_load(&lib, DB_FILE)) {
        printf("Файл %s не найден или не прочитан, начата пустая база.\n", DB_FILE);
    }

    run_menu(&lib, DB_FILE);

    library_free(&lib);
    return 0;
}
