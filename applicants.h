#ifndef APPLICANTS_H
#define APPLICANTS_H

struct Applicant {
    char surename[100];
    int points;
    int grade;
};

void selection_sort(struct Applicant a[], int n);
void assign_grades(struct Applicant applicants[], int n, int k1, int k2, int k3);
int save_applicants(const struct Applicant applicants[], int n, const char *filename);
int load_applicants(struct Applicant applicants[], int capacity, const char *filename);
void show_data(const struct Applicant applicants[], int n);
void show_matching_applicants(const struct Applicant applicants[], int n, const char *surname);

#endif
