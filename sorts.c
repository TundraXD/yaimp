#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>

#define SIZES_COUNT 4
#define ALGO_COUNT 3

static unsigned long long moves;

void bubble_sort(int *a, int n)
{
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
                moves++;
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void insertion_sort(int *a, int n)
{
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            moves++;
            j--;
        }
        a[j + 1] = key;
    }
}

static void merge(int *a, int *tmp, int left, int mid, int right)
{
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            tmp[k++] = a[j++];
        }
        moves++;
    }
    while (i <= mid) {
        tmp[k++] = a[i++];
        moves++;
    }
    while (j <= right) {
        tmp[k++] = a[j++];
        moves++;
    }
    for (k = left; k <= right; k++) {
        a[k] = tmp[k];
    }
}

static void merge_sort_rec(int *a, int *tmp, int left, int right)
{
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    merge_sort_rec(a, tmp, left, mid);
    merge_sort_rec(a, tmp, mid + 1, right);
    merge(a, tmp, left, mid, right);
}

void merge_sort(int *a, int n)
{
    int *tmp = (int *)malloc(n * sizeof(int));
    if (tmp == NULL) {
        fprintf(stderr, "Ошибка выделения памяти\n");
        exit(1);
    }
    merge_sort_rec(a, tmp, 0, n - 1);
    free(tmp);
}

int is_sorted(const int *a, int n)
{
    for (int i = 1; i < n; i++) {
        if (a[i - 1] > a[i]) {
            return 0;
        }
    }
    return 1;
}

void print_line(void)
{
    printf("+----------+-----------------------+-------------------------+-------------------------+\n");
}

int main(void)
{
    setlocale(LC_ALL, "");
    srand((unsigned int)time(NULL));

    int sizes[SIZES_COUNT] = {10, 1000, 10000, 100000};
    const char *names[ALGO_COUNT] = {"Пузырьком", "Вставками", "Слиянием"};
    void (*sorts[ALGO_COUNT])(int *, int) = {bubble_sort, insertion_sort, merge_sort};

    double times[SIZES_COUNT][ALGO_COUNT];
    unsigned long long counts[SIZES_COUNT][ALGO_COUNT];
    int correct[SIZES_COUNT][ALGO_COUNT];

    for (int s = 0; s < SIZES_COUNT; s++) {
        int n = sizes[s];
        int *original = (int *)malloc(n * sizeof(int));
        int *work = (int *)malloc(n * sizeof(int));
        if (original == NULL || work == NULL) {
            fprintf(stderr, "Ошибка выделения памяти\n");
            free(original);
            free(work);
            return 1;
        }

        for (int i = 0; i < n; i++) {
            original[i] = rand();
        }

        for (int k = 0; k < ALGO_COUNT; k++) {
            memcpy(work, original, n * sizeof(int));
            moves = 0;

            clock_t start = clock();
            sorts[k](work, n);
            clock_t end = clock();

            times[s][k] = (double)(end - start) / CLOCKS_PER_SEC;
            counts[s][k] = moves;
            correct[s][k] = is_sorted(work, n);
        }

        free(original);
        free(work);
    }

    printf("\nВремя работы (секунды) и количество перестановок\n");
    for (int k = 0; k < ALGO_COUNT; k++) {
        printf("\nСортировка: %s\n", names[k]);
        printf("+------------+----------------+----------------------+--------------+\n");
        printf("| %-10s | %-14s | %-20s | %-12s |\n", "Размер", "Время, с", "Перестановки", "Проверка");
        printf("+------------+----------------+----------------------+--------------+\n");
        for (int s = 0; s < SIZES_COUNT; s++) {
            printf("| %-10d | %-14.6f | %-20llu | %-12s |\n",
                   sizes[s], times[s][k], counts[s][k], correct[s][k] ? "OK" : "ОШИБКА");
        }
        printf("+------------+----------------+----------------------+--------------+\n");
    }

    printf("\nСводная таблица времени (секунды)\n");
    print_line();
    printf("| %-8s | %-21s | %-23s | %-23s |\n", "Размер", names[0], names[1], names[2]);
    print_line();
    for (int s = 0; s < SIZES_COUNT; s++) {
        printf("| %-8d | %-21.6f | %-23.6f | %-23.6f |\n",
               sizes[s], times[s][0], times[s][1], times[s][2]);
    }
    print_line();

    return 0;
}
