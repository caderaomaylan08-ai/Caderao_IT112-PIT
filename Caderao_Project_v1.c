#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_APPLICANTS 100
#define NAME_LEN 80
#define COURSE_LEN 60
#define INPUT_LEN 120
#define MIN_GWA 1.00f
#define MAX_GWA 5.00f
#define QUALIFYING_GWA 2.00f

char names[MAX_APPLICANTS][NAME_LEN];
char courses[MAX_APPLICANTS][COURSE_LEN];
float gwa[MAX_APPLICANTS];
int n = 0;

void readLine(const char *prompt, char destination[], int size) {
    int ch;
    printf("%s", prompt);

    if (fgets(destination, size, stdin) == NULL) {
        destination[0] = '\0';
        return;
    }

    if (strchr(destination, '\n') == NULL) {
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    } else {
        destination[strcspn(destination, "\n")] = '\0';
    }
}

void toTitleCase(char text[]) {
    int i;
    int newWord = 1;

    for (i = 0; text[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)text[i];

        if (isalpha(ch)) {
            text[i] = (char)(newWord ? toupper(ch) : tolower(ch));
            newWord = 0;
        } else if (isspace(ch) || ch == '-') {
            newWord = 1;
        }
    }
}

float readGWA(void) {
    char input[INPUT_LEN];
    char *end;
    float value;

    while (1) {
        readLine("Enter GWA (1.00 to 5.00): ", input, INPUT_LEN);
        value = strtof(input, &end);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (input[0] != '\0' && end != input && *end == '\0' &&
            value >= MIN_GWA && value <= MAX_GWA) {
            return value;
        }

        printf("Invalid GWA. Enter a number from 1.00 to 5.00.\n");
    }
}

int readPosition(const char *prompt, int count) {
    char input[INPUT_LEN];
    char *end;
    long value;

    while (1) {
        readLine(prompt, input, INPUT_LEN);
        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (input[0] != '\0' && end != input && *end == '\0' &&
            value >= 1 && value <= count) {
            return (int)value - 1;
        }

        printf("Invalid position. Enter a number from 1 to %d.\n", count);
    }
}

void loadSampleRecords(void) {
    strcpy(names[0], "Ana Cruz");
    strcpy(courses[0], "BS Information Technology");
    gwa[0] = 1.50f;

    strcpy(names[1], "Mark Santos");
    strcpy(courses[1], "BS Computer Science");
    gwa[1] = 1.85f;

    strcpy(names[2], "Liza Reyes");
    strcpy(courses[2], "BS Business Administration");
    gwa[2] = 2.25f;

    strcpy(names[3], "John Garcia");
    strcpy(courses[3], "BS Information Technology");
    gwa[3] = 1.75f;

    strcpy(names[4], "Mia Flores");
    strcpy(courses[4], "BS Education");
    gwa[4] = 2.00f;

    n = 5;
}

void displayApplicants(int count) {
    int i;

    if (count == 0) {
        printf("\nNo applicant records to display.\n");
        return;
    }

    printf("\n%-5s %-25s %-38s %-8s %-12s\n",
           "No.", "NAME", "COURSE", "GWA", "STATUS");
    printf("---------------------------------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-5d %-25s %-38s %-8.2f %-12s\n",
               i + 1, names[i], courses[i], gwa[i],
               gwa[i] <= QUALIFYING_GWA ? "Qualified" : "Not qualified");
    }
}

void addApplicant(void) {
    char enteredName[INPUT_LEN];
    char enteredCourse[INPUT_LEN];

    if (n >= MAX_APPLICANTS) {
        printf("\nThe applicant list is full. Cannot add another record.\n");
        return;
    }

    readLine("Enter applicant name: ", enteredName, INPUT_LEN);
    if (strlen(enteredName) == 0 || strlen(enteredName) >= NAME_LEN) {
        printf("Invalid name. Name must contain 1 to %d characters.\n", NAME_LEN - 1);
        return;
    }

    readLine("Enter course: ", enteredCourse, INPUT_LEN);
    if (strlen(enteredCourse) == 0 || strlen(enteredCourse) >= COURSE_LEN) {
        printf("Invalid course. Course must contain 1 to %d characters.\n", COURSE_LEN - 1);
        return;
    }

    toTitleCase(enteredName);
    toTitleCase(enteredCourse);

    strcpy(names[n], enteredName);
    strcpy(courses[n], enteredCourse);
    gwa[n] = readGWA();
    n++;

    printf("Applicant added successfully.\n");
}

void updateApplicant(void) {
    int index;
    int choice;
    char input[INPUT_LEN];

    if (n == 0) {
        printf("\nThere are no records to update.\n");
        return;
    }

    displayApplicants(n);
    index = readPosition("Enter applicant number to update: ", n);

    printf("\n1. Update name\n2. Update course\n3. Update GWA\n");
    readLine("Choose field: ", input, INPUT_LEN);
    choice = atoi(input);

    if (choice == 1) {
        readLine("Enter new name: ", input, INPUT_LEN);
        if (strlen(input) == 0 || strlen(input) >= NAME_LEN) {
            printf("Invalid name length. Update cancelled.\n");
            return;
        }
        toTitleCase(input);
        strcpy(names[index], input);
    } else if (choice == 2) {
        readLine("Enter new course: ", input, INPUT_LEN);
        if (strlen(input) == 0 || strlen(input) >= COURSE_LEN) {
            printf("Invalid course length. Update cancelled.\n");
            return;
        }
        toTitleCase(input);
        strcpy(courses[index], input);
    } else if (choice == 3) {
        gwa[index] = readGWA();
    } else {
        printf("Invalid field choice. Update cancelled.\n");
        return;
    }

    printf("Applicant record updated successfully.\n");
}

void deleteApplicant(void) {
    int index;
    int i;

    if (n == 0) {
        printf("\nThere are no records to delete.\n");
        return;
    }

    displayApplicants(n);
    index = readPosition("Enter applicant number to delete: ", n);

    for (i = index; i < n - 1; i++) {
        strcpy(names[i], names[i + 1]);
        strcpy(courses[i], courses[i + 1]);
        gwa[i] = gwa[i + 1];
    }

    n--;
    printf("Applicant record deleted successfully.\n");
}

void searchApplicants(void) {
    char query[INPUT_LEN];
    char loweredQuery[INPUT_LEN];
    char loweredText[NAME_LEN + COURSE_LEN + 2];
    int field;
    int i, j, found = 0;

    if (n == 0) {
        printf("\nThere are no records to search.\n");
        return;
    }

    printf("\nSearch field: 1. Name  2. Course\n");
    readLine("Choose field: ", query, INPUT_LEN);
    field = atoi(query);

    if (field != 1 && field != 2) {
        printf("Invalid search field.\n");
        return;
    }

    readLine("Enter search text: ", query, INPUT_LEN);
    if (strlen(query) == 0) {
        printf("Search text cannot be empty.\n");
        return;
    }

    strcpy(loweredQuery, query);
    for (j = 0; loweredQuery[j] != '\0'; j++) {
        loweredQuery[j] = (char)tolower((unsigned char)loweredQuery[j]);
    }

    printf("\nSearch results:\n");
    printf("%-5s %-25s %-38s %-8s\n", "No.", "NAME", "COURSE", "GWA");
    for (i = 0; i < n; i++) {
        strcpy(loweredText, field == 1 ? names[i] : courses[i]);

        for (j = 0; loweredText[j] != '\0'; j++) {
            loweredText[j] = (char)tolower((unsigned char)loweredText[j]);
        }

        if (strstr(loweredText, loweredQuery) != NULL) {
            printf("%-5d %-25s %-38s %-8.2f\n",
                   i + 1, names[i], courses[i], gwa[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("No matching applicant found.\n");
    }
}

void sortByName(void) {
    int i, j;
    char tempName[NAME_LEN];
    char tempCourse[COURSE_LEN];
    float tempGWA;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (strcmp(names[j], names[j + 1]) > 0) {
                strcpy(tempName, names[j]);
                strcpy(names[j], names[j + 1]);
                strcpy(names[j + 1], tempName);

                strcpy(tempCourse, courses[j]);
                strcpy(courses[j], courses[j + 1]);
                strcpy(courses[j + 1], tempCourse);

                tempGWA = gwa[j];
                gwa[j] = gwa[j + 1];
                gwa[j + 1] = tempGWA;
            }
        }
    }

    printf("Records sorted by applicant name (A-Z).\n");
}

void sortByGWA(void) {
    int i, j;
    char tempName[NAME_LEN];
    char tempCourse[COURSE_LEN];
    float tempGWA;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (gwa[j] > gwa[j + 1]) {
                tempGWA = gwa[j];
                gwa[j] = gwa[j + 1];
                gwa[j + 1] = tempGWA;

                strcpy(tempName, names[j]);
                strcpy(names[j], names[j + 1]);
                strcpy(names[j + 1], tempName);

                strcpy(tempCourse, courses[j]);
                strcpy(courses[j], courses[j + 1]);
                strcpy(courses[j + 1], tempCourse);
            }
        }
    }

    printf("Records sorted by GWA (lowest to highest).\n");
}

void displayQualifiedApplicants(void) {
    int i;
    int qualifiedCount = 0;

    sortByGWA();

    printf("\nQUALIFIED SCHOLARSHIP APPLICANTS (GWA 2.00 OR BETTER)\n");
    printf("%-5s %-25s %-38s %-8s\n", "No.", "NAME", "COURSE", "GWA");

    for (i = 0; i < n; i++) {
        if (gwa[i] <= QUALIFYING_GWA) {
            printf("%-5d %-25s %-38s %-8.2f\n",
                   ++qualifiedCount, names[i], courses[i], gwa[i]);
        }
    }

    if (qualifiedCount == 0) {
        printf("No applicants currently meet the GWA requirement.\n");
    }
}

int main(void) {
    char input[INPUT_LEN];
    int choice;

    loadSampleRecords();

    do {
        printf("\n===============================================\n");
        printf(" SCHOLARSHIP APPLICANTS RECORD MANAGEMENT\n");
        printf("===============================================\n");
        printf("1. Add applicant\n");
        printf("2. Display all applicants\n");
        printf("3. Update applicant\n");
        printf("4. Delete applicant\n");
        printf("5. Search by name or course\n");
        printf("6. Sort applicants by name (A-Z)\n");
        printf("7. Sort applicants by GWA\n");
        printf("8. Display qualified applicants (GWA <= 2.00)\n");
        printf("9. Exit\n");

        readLine("Enter your choice: ", input, INPUT_LEN);
        choice = atoi(input);

        switch (choice) {
            case 1: addApplicant(); break;
            case 2: displayApplicants(n); break;
            case 3: updateApplicant(); break;
            case 4: deleteApplicant(); break;
            case 5: searchApplicants(); break;
            case 6: sortByName(); displayApplicants(n); break;
            case 7: sortByGWA(); displayApplicants(n); break;
            case 8: displayQualifiedApplicants(); break;
            case 9: printf("Thank you for using the system. Goodbye!\n"); break;
            default: printf("Invalid menu choice. Please select 1 to 9.\n");
        }
    } while (choice != 9);

    return 0;
}
