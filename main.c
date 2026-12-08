#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "applicants.h"
#define FILE_PATH "data.txt"
#define MAX_APPLICANTS 100

static int finish_input_line(void)
{
    int only_spaces = 1;
    int character;
    while ((character = getchar()) != '\n' && character != EOF) {
        if (!isspace((unsigned char)character)) {
            only_spaces = 0;
        }
    }
    return only_spaces;
}

static int read_surname(char surname[100])
{
    const char *surname_characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz'-";
    printf("Введите фамилию латиницей:\n");
    int fields = scanf("%99[^\n]", surname);
    int valid_line = finish_input_line();
    if (fields != 1 || !valid_line || strspn(surname, surname_characters) != strlen(surname)) {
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
    int valid_line = finish_input_line();
    if (fields != 1 || !valid_line || points < 0 || points > INT_MAX) {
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
    int fields = scanf("%3d", &number);
    int valid_number = finish_input_line();
    if (fields != 1 || !valid_number || number < 0 || number > count) {
        puts("Введите номер из списка.");
        return 0;
    }
    return number;
}

int main(){

    SetConsoleCP(1251);
    SetConsoleOutputCP(CP_UTF8);

    struct Applicant applicants[MAX_APPLICANTS];
    int count = load_applicants(applicants, MAX_APPLICANTS, FILE_PATH);
    if (count < 0){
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
    int chose;
    int fields = scanf("%1d", &chose);
    if (fields == EOF) {
        return EXIT_SUCCESS;
    }
    int valid_line = finish_input_line();
    if (fields != 1 || !valid_line || chose < 0 || chose > 6) {
        puts("Введите номер пункта меню.");
        continue;
    }
    switch (chose){
        case 0:
            return EXIT_SUCCESS;
        case 1:
            show_data(applicants, count);
            break;
        case 2: {
            char surname[sizeof applicants[0].surename];
            if (read_surname(surname)) {
                show_matching_applicants(applicants, count, surname);
            }
            break;
        }
        case 3: {
            if (count == MAX_APPLICANTS) {
                puts("В списке больше нет места.");
                break;
            }

            struct Applicant new_applicant = {0};
            if (!read_applicant(&new_applicant)) {
                break;
            }

            applicants[count] = new_applicant;
            if (!save_applicants(applicants, count + 1, FILE_PATH)) {
                break;
            }
            count++;
            puts("Абитуриент добавлен.");
            break;
        }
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
            if (!save_applicants(applicants, count, FILE_PATH)) {
                return EXIT_FAILURE;
            }
            puts("Запись изменена.");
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
            if (!save_applicants(applicants, count - 1, FILE_PATH)) {
                return EXIT_FAILURE;
            }
            count--;
            puts("Запись удалена.");
            break;
        }
        case 6:

            selection_sort(applicants, count);
            assign_grades(applicants, count, 25, 25, 25);
            if (save_applicants(applicants, count, FILE_PATH) == 0){
                return EXIT_FAILURE;
            }
            break;

    }
    }
}
