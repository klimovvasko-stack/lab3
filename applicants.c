#include <errno.h>
#include <process.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "applicants.h"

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

void assign_grades(struct Applicant applicants[], int n, int k1, int k2, int k3)
{
    int count5 = n * k1 / 100;
    int count4 = n * k2 / 100;
    int count3 = n * k3 / 100;

    for (int i = 0; i < n; i++) {
        if (i < count5) {
            applicants[i].grade = 5;
        } else if (i < count5 + count4) {
            applicants[i].grade = 4;
        } else if (i < count5 + count4 + count3) {
            applicants[i].grade = 3;
        } else {
            applicants[i].grade = 2;
        }
    }
}

int save_applicants(const struct Applicant applicants[], int n, const char *filename)
{
    char temporary_file[MAX_PATH];
    int length = snprintf(temporary_file, sizeof temporary_file, "%s.%d.tmp", filename, _getpid());
    if (length < 0 || (size_t)length >= sizeof temporary_file) {
        fprintf(stderr, "Не удалось обработать имя файла %s.\n", filename);
        return 0;
    }

    FILE *file = fopen(temporary_file, "w");
    if (file == NULL) {
        fprintf(stderr, "Не удалось создать временный файл для записи в %s.\n", filename);
        return 0;
    }

    int saved = 1;
    for (int i = 0; i < n; i++) {
        if (fprintf(file, "%s %d %d\n", applicants[i].surename,
                    applicants[i].points, applicants[i].grade) < 0) {
            saved = 0;
            break;
        }
    }
    if (fclose(file) != 0) {
        saved = 0;
    }

    if (saved && MoveFileExA(temporary_file, filename, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        return 1;
    }
    remove(temporary_file);
    fprintf(stderr, "Не удалось сохранить файл %s.\n", filename);
    return 0;
}

int load_applicants(struct Applicant applicants[], int capacity, const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        if (errno == ENOENT) {
            return 0;
        }
        fprintf(stderr, "Не удалось открыть файл %s для чтения.\n", filename);
        return -1;
    }

    int count = 0;
    int fields_read;
    struct Applicant loaded = {0};
    while ((fields_read = fscanf(file, "%99s %d %d",
                                loaded.surename, &loaded.points, &loaded.grade)) == 3) {
        if (count >= capacity) {
            fclose(file);
            fprintf(stderr, "В файле %s больше %d записей.\n", filename, capacity);
            return -1;
        }
        applicants[count] = loaded;
        count++;
    }
    int read_error = ferror(file);
    fclose(file);
    if (read_error || fields_read != EOF) {
        fprintf(stderr, "Не удалось прочитать запись из файла %s.\n", filename);
        return -1;
    }
    return count;
}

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

void show_matching_applicants(const struct Applicant applicants[], int n, const char *surname)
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
