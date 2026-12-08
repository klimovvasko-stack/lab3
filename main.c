#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "applicants.h"
#define FILE_PATH "data.txt"
#define MAX_APPLICANTS 100

static int finish_input_line(void);
static int read_surname(char [100]);
static int read_applicant(struct Applicant *);
static int select_applicant(const struct Applicant[], int);

int main(void)
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(CP_UTF8);

    struct Applicant applicants[MAX_APPLICANTS] = {0};
    int count = load_applicants(applicants, MAX_APPLICANTS, FILE_PATH);
    if (count < 0) {
        return EXIT_FAILURE;
    }

    while (1) {
        puts("========================= МЕНЮ =========================");
        puts("1. Показать всех абитуриентов.");
        puts("2. Найти абитуриента по фамилии.");
        puts("3. Добавить запись.");
        puts("4. Изменить запись.");
        puts("5. Удалить запись.");
        puts("6. Отсортировать список и выставить оценки по процентам.");
        puts("0. Выйти");

        printf("Выберите пункт:\n");
        int choice;
        int fields = scanf("%1d", &choice);
        if (fields == EOF) {
            return EXIT_SUCCESS;
        }
        if (!finish_input_line() || fields != 1 || choice < 0 || choice > 6) {
            puts("Введите номер пункта меню.");
            continue;
        }

        const char *saved_message = NULL;
        switch (choice) {
        case 0:
            return EXIT_SUCCESS;
        case 1:
            show_data(applicants, count);
            break;
        case 2: {
            char surname[sizeof(applicants[0].surename)];
            if (read_surname(surname)) {
                show_matching_applicants(applicants, count, surname);
            }
            break;
        }
        case 3:
            if (count == MAX_APPLICANTS) {
                puts("В списке больше нет места.");
                break;
            }

            if (read_applicant(&applicants[count])) {
                count++;
                saved_message = "Абитуриент добавлен.";
            }
            break;
        case 4: {
            int number = select_applicant(applicants, count);
            if (number == 0) {
                break;
            }

            puts("Введите новые данные:");
            struct Applicant updated = {0};
            if (!read_applicant(&updated)) {
                break;
            }

            int index = number - 1;
            if (updated.points == applicants[index].points) {
                updated.grade = applicants[index].grade;
            }
            applicants[index] = updated;
            saved_message = "Запись изменена.";
            break;
        }
        case 5: {
            int number = select_applicant(applicants, count);
            if (number == 0) {
                break;
            }

            for (int i = number - 1; i < count - 1; i++) {
                applicants[i] = applicants[i + 1];
            }
            count--;
            saved_message = "Запись удалена.";
            break;
        }
        case 6: {
            if (count == 0) {
                puts("Список абитуриентов пуст.");
                break;
            }

            int percentages[3];
            int group;
            for (group = 0; group < 3; group++) {
                printf("Введите процент для оценки %d:\n", 5 - group);
                int fields_read = scanf("%d", &percentages[group]);
                if (!finish_input_line() || fields_read != 1 || percentages[group] < 0 || percentages[group] > 100) {
                    puts("Введите целый процент от 0 до 100.");
                    break;
                }
            }
            if (group < 3) {
                break;
            }
            if (percentages[0] + percentages[1] + percentages[2] > 100) {
                puts("Сумма трёх процентов должна быть не больше 100.");
                break;
            }

            selection_sort(applicants, count);
            assign_grades(applicants, count, percentages[0], percentages[1], percentages[2]);
            saved_message = "Оценки выставлены.";
            break;
        }
        }

        if (saved_message != NULL) {
            if (!save_applicants(applicants, count, FILE_PATH)) {
                return EXIT_FAILURE;
            }
            puts(saved_message);
        }
    }
}

static int finish_input_line(void)
{
    int only_spaces = 1;
    int character;
    while ((character = getchar()) != '\n' && character != EOF) {
        if (!isspace(character)) {
            only_spaces = 0;
        }
    }
    return only_spaces;
}

static int read_surname(char surname[100])
{
    printf("Введите фамилию латиницей:\n");
    int fields = scanf("%99[ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz'-]", surname);
    if (!finish_input_line() || fields != 1) {
        puts("Введите фамилию латиницей, без пробелов, до 99 символов.");
        return 0;
    }
    return 1;
}

static int read_applicant(struct Applicant *applicant)
{
    if (!read_surname(applicant->surename)) {
        return 0;
    }

    printf("Введите баллы:\n");
    long long points;
    int fields = scanf("%11lld", &points);
    if (!finish_input_line() || fields != 1 || points < 0 || points > INT_MAX) {
        puts("Баллы должны быть целым неотрицательным числом.");
        return 0;
    }

    applicant->points = (int)points;
    applicant->grade = 0;
    return 1;
}

static int select_applicant(const struct Applicant applicants[], int count)
{
    show_data(applicants, count);
    if (count == 0) {
        return 0;
    }

    printf("Введите номер записи (0 — отмена):\n");
    int number;
    int fields = scanf("%d", &number);
    if (!finish_input_line() || fields != 1 || number < 0 || number > count) {
        puts("Введите номер из списка.");
        return 0;
    }
    return number;
}
