#include <stdio.h>
#include <stdlib.h>
#include "applicants.h"

int main(){
    struct Applicant applicants[3] = {
    {"Ivanov", 87, 0},
    {"Petrov", 65, 0},
    {"Sidorov", 94, 0}
    };

    selection_sort(applicants, 4);
    assign_grades(applicants, 4, 25, 25, 25);


    for (int i = 0; i < 3; i++){
        printf("%s, %d, %d\n", applicants[i].surename, 
            applicants[i].points, applicants[i].grade);
    }

    return EXIT_SUCCESS;
}