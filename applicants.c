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