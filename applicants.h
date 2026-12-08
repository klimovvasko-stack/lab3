#ifndef APPLICANTS_H
#define APPLICANTS_H

struct Applicant {
    char surename[100];
    int points;
    int grade;
};

void selection_sort(struct Applicant a[], int n);
void assign_grades(struct Applicant applicants[], int n, int k1, int k2, int k3);

#endif