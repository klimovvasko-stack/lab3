#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "applicants.h"
#define FILE_PATH "data.txt"
#define MAX_APPLICANTS 100

int main(){

    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    struct Applicant applicants[MAX_APPLICANTS];
    int count = load_applicants(applicants, MAX_APPLICANTS, FILE_PATH);
    if (count < 0){
        return EXIT_FAILURE;
    }


    int chose;

    do{
    puts("========================= МЕНЮ =========================");
    puts("1. Показать всех абитуриентов.");
    puts("2. Найти абитуриента по фамилии.");
    puts("3. Добавить запись.");
    puts("4. Изменить запись.");
    puts("5. Удалить запись.");
    puts("6. Отсортировать список и выставить оценки по процентам.");
    puts("0. Выйти");

    if (scanf("%d", &chose) != 1){
        return EXIT_FAILURE;
    }
    switch (chose){
        case 1:
            show_data(applicants, count);
            break;
        case 2:

            break;
        case 3:

            break;
        case 4:

            break;
        case 5:

            break;
        case 6:

            selection_sort(applicants, count);
            assign_grades(applicants, count, 25, 25, 25);
            if (save_applicants(applicants, count, FILE_PATH) == 0){
                return EXIT_FAILURE;
            }
            break;

    }
    } while (chose != 0);

    return EXIT_SUCCESS;
}
