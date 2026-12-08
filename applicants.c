#include <errno.h>
#include <stdio.h>
#include <string.h>
#include "applicants.h"

// Сортировка выбором по убыванию баллов
void selection_sort(struct Applicant a[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        int max_index = i;

        for (int j = i + 1; j < n; j++) {
            if (a[j].points > a[max_index].points) {
                max_index = j;
            }
        }

        if (max_index != i) {
            struct Applicant temp = a[i];
            a[i] = a[max_index];
            a[max_index] = temp;
        }
    }
}

// Распределение оценок по процентам
void assign_grades(struct Applicant applicants[],
                   int n, int k1, int k2, int k3)
{
    int percentages[4] = {k1, k2, k3, 100 - k1 - k2 - k3};
    int counts[4];
    int remainders[4];
    int assigned = 0;
    for (int group = 0; group < 4; group++) {
        int share = n * percentages[group];
        counts[group] = share / 100;
        remainders[group] = share % 100;
        assigned += counts[group];
    }

    // Свободное место достаётся группе с наибольшим остатком.
    while (assigned < n) {
        int best_group = 0;
        for (int group = 1; group < 4; group++) {
            if (remainders[group] > remainders[best_group]) {
                best_group = group;
            }
        }
        counts[best_group]++;
        remainders[best_group] = -1;
        assigned++;
    }

    int index = 0;
    for (int group = 0; group < 4; group++) {
        for (int i = 0; i < counts[group]; i++) {
            applicants[index].grade = 5 - group;
            index++;
        }
    }
}

// Сохранение абитуриентов в текстовый файл
int save_applicants(const struct Applicant applicants[],
                    int n, const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Не удалось открыть файл %s.\n", filename);
        return 0;
    }

    for (int i = 0; i < n; i++) {
        if (fprintf(file, "%s %d %d\n", applicants[i].surename,
                    applicants[i].points, applicants[i].grade) < 0) {
            fprintf(stderr, "Ошибка записи в файл.\n");
            fclose(file);
            return 0;
        }
    }

    if (fclose(file) != 0) {
        fprintf(stderr, "Ошибка закрытия файла.\n");
        return 0;
    }

    return 1;
}

// Загрузка абитуриентов из текстового файла
int load_applicants(struct Applicant applicants[],
                    int capacity, const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Не удалось открыть файл %s.\n", filename);
        return -1;
    }

    int count = 0;
    int fields_read;
    struct Applicant loaded = {0};
    while ((fields_read = fscanf(file, "%99s %d %d",
                                loaded.surename, &loaded.points, &loaded.grade)) == 3) {
        if (count >= capacity) {
            fclose(file);
            fprintf(stderr, "Превышен размер массива.\n");
            return -1;
        }

        applicants[count] = loaded;
        count++;
    }

    fclose(file);
    return count;
}

// Вывод всех абитуриентов
void show_data(const struct Applicant applicants[], int n)
{
    if (n == 0) {
        puts("Список абитуриентов пуст.");
        return;
    }

    printf("Записей: %d\n", n);
    puts("Номер | Фамилия | Баллы | Оценка");
    for (int i = 0; i < n; i++) {
        printf("%d | %s | %d | %d\n", i + 1, applicants[i].surename,
               applicants[i].points, applicants[i].grade);
    }
}

// Поиск абитуриентов по фамилии
void show_matching_applicants(const struct Applicant applicants[],
                              int n, const char *surname)
{
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(applicants[i].surename, surname) == 0) {
            printf("%s | баллы: %d | оценка: %d\n", applicants[i].surename,
                   applicants[i].points, applicants[i].grade);
            found = 1;
        }
    }

    if (!found) {
        puts("Абитуриенты с такой фамилией не найдены.");
    }
}
