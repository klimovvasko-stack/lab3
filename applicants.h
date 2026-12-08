#ifndef APPLICANTS_H
#define APPLICANTS_H

struct Applicant {
    char surename[100];
    int points;
    int grade;
};

void selection_sort(struct Applicant[], int);
void assign_grades(struct Applicant[], int, int, int, int);
int save_applicants(const struct Applicant[], int, const char *);
int load_applicants(struct Applicant[], int, const char *);
void show_data(const struct Applicant[], int);
void show_matching_applicants(const struct Applicant[], int, const char *);

#endif
