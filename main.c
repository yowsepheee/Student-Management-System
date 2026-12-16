
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX 100
#define SUBJECTS 5
#define NAME_LENGTH 100
#define FILE_NAME "students.txt"

typedef struct {
    int id;
    char name[NAME_LENGTH];
    int marks[SUBJECTS];
} Student;

Student students[MAX];
int count = 0;

const char *subjects[SUBJECTS] = {
    "Maths", "Physics", "Chemistry", "Computer", "English"
};

/* EXTERNAL MASM FUNCTION */
extern int calculateTotalASM(int marks[]);

/* INPUT FUNCTIONS */

void readLine(char buffer[], size_t size) {
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    /* Clear remaining input if line was too long */
    if (strchr(buffer, '\0') == buffer + size - 1) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
}

int readInt(const char *message) {
    char buffer[100];
    char *end;
    long value;

    while (1) {
        printf("%s", message);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
            return 0;

        errno = 0;
        value = strtol(buffer, &end, 10);

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r')
            end++;

        if (end != buffer && *end == '\0' &&
            errno != ERANGE &&
            value >= -2147483647L - 1 &&
            value <= 2147483647L) {
            return (int)value;
        }

        printf("Invalid input! Enter an integer.\n");
    }
}

/* STUDENT SEARCH */

int findStudent(int id) {
    for (int i = 0; i < count; i++) {
        if (students[i].id == id)
            return i;
    }

    return -1;
}

/* SAVE RECORDS */

void saveStudents() {
    FILE *fp = fopen(FILE_NAME, "w");

    if (fp == NULL) {
        printf("Error saving student records!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s", students[i].id,
                students[i].name);

        for (int j = 0; j < SUBJECTS; j++)
            fprintf(fp, "|%d", students[i].marks[j]);

        fprintf(fp, "\n");
    }

    fclose(fp);
}

/* LOAD RECORDS */

void loadStudents() {
    FILE *fp = fopen(FILE_NAME, "r");
    char line[512];

    count = 0;

    if (fp == NULL)
        return;

    while (fgets(line, sizeof(line), fp) != NULL &&
           count < MAX) {

        Student s;
        char *token;

        line[strcspn(line, "\r\n")] = '\0';

        token = strtok(line, "|");
        if (token == NULL)
            continue;

        s.id = atoi(token);

        token = strtok(NULL, "|");
        if (token == NULL)
            continue;

        strncpy(s.name, token, NAME_LENGTH - 1);
        s.name[NAME_LENGTH - 1] = '\0';

        int valid = 1;

        for (int j = 0; j < SUBJECTS; j++) {
            token = strtok(NULL, "|");

            if (token == NULL) {
                valid = 0;
                break;
            }

            s.marks[j] = atoi(token);
        }

        if (valid && s.id > 0 &&
            findStudent(s.id) == -1) {
            students[count++] = s;
        }
    }

    fclose(fp);
}

/* ADD STUDENT */

void addStudent() {
    if (count >= MAX) {
        printf("Student limit reached!\n");
        return;
    }

    Student s;

    s.id = readInt("Enter Student ID: ");

    if (s.id <= 0 || findStudent(s.id) != -1) {
        printf("Invalid or duplicate ID!\n");
        return;
    }

    printf("Enter Student Name: ");
    readLine(s.name, sizeof(s.name));

    if (strlen(s.name) == 0 ||
        strchr(s.name, '|') != NULL) {
        printf("Invalid name!\n");
        return;
    }

    for (int i = 0; i < SUBJECTS; i++) {
        char message[100];

        snprintf(message, sizeof(message),
                 "Enter %s Marks (0-100): ", subjects[i]);

        while (1) {
            s.marks[i] = readInt(message);

            if (s.marks[i] >= 0 && s.marks[i] <= 100)
                break;

            printf("Marks must be between 0 and 100.\n");
        }
    }

    students[count++] = s;
    saveStudents();

    printf("\nStudent added successfully!\n");
}

/* DISPLAY STUDENTS */

void displayStudents() {
    if (count == 0) {
        printf("\nNo student records found!\n");
        return;
    }

    printf("\n========== STUDENT RECORDS ==========\n");

    for (int i = 0; i < count; i++) {
        printf("\nID: %d\n", students[i].id);
        printf("Name: %s\n", students[i].name);

        for (int j = 0; j < SUBJECTS; j++) {
            printf("%s: %d\n",
                   subjects[j], students[i].marks[j]);
        }

        printf("-------------------------------------\n");
    }
}

/* SEARCH STUDENT */

void searchStudent() {
    int id = readInt("Enter Student ID to search: ");
    int index = findStudent(id);

    if (index == -1) {
        printf("Student not found!\n");
        return;
    }

    printf("\nStudent Found!\n");
    printf("ID: %d\n", students[index].id);
    printf("Name: %s\n", students[index].name);

    for (int i = 0; i < SUBJECTS; i++) {
        printf("%s: %d\n",
               subjects[i], students[index].marks[i]);
    }
}

/* UPDATE STUDENT */

void updateStudent() {
    int id = readInt("Enter Student ID to update: ");
    int index = findStudent(id);

    if (index == -1) {
        printf("Student not found!\n");
        return;
    }

    char newName[NAME_LENGTH];

    printf("Enter New Name: ");
    readLine(newName, sizeof(newName));

    if (strlen(newName) == 0 ||
        strchr(newName, '|') != NULL) {
        printf("Invalid name! Update cancelled.\n");
        return;
    }

    strcpy(students[index].name, newName);

    for (int i = 0; i < SUBJECTS; i++) {
        char message[100];

        snprintf(message, sizeof(message),
                 "Enter New %s Marks: ", subjects[i]);

        while (1) {
            int mark = readInt(message);

            if (mark >= 0 && mark <= 100) {
                students[index].marks[i] = mark;
                break;
            }

            printf("Marks must be between 0 and 100.\n");
        }
    }

    saveStudents();
    printf("Student updated successfully!\n");
}

/* DELETE STUDENT */

void deleteStudent() {
    int id = readInt("Enter Student ID to delete: ");
    int index = findStudent(id);

    if (index == -1) {
        printf("Student not found!\n");
        return;
    }

    for (int i = index; i < count - 1; i++)
        students[i] = students[i + 1];

    count--;

    saveStudents();

    printf("Student deleted successfully!\n");
}

/* TOTAL MARKS - MASM */

int calculateTotal(int marks[]) {
    return calculateTotalASM(marks);
}

/* TOTAL AND AVERAGE */

void calculateMarks() {
    int id = readInt("Enter Student ID: ");
    int index = findStudent(id);

    if (index == -1) {
        printf("Student not found!\n");
        return;
    }

    int total = calculateTotal(students[index].marks);
    float average = total / (float)SUBJECTS;

    printf("\n========== MARKS REPORT ==========\n");
    printf("Student: %s\n", students[index].name);
    printf("Total Marks: %d / 500\n", total);
    printf("Average Marks: %.2f\n", average);
}

/* MAIN */

int main() {
    int choice;

    loadStudents();

    printf("====================================\n");
    printf(" STUDENT MANAGEMENT SYSTEM\n");
    printf(" C + MASM ASSEMBLY\n");
    printf("====================================\n");

    do {
        printf("\n1. Add Student");
        printf("\n2. Display Students");
        printf("\n3. Search Student");
        printf("\n4. Update Student");
        printf("\n5. Delete Student");
        printf("\n6. Calculate Total and Average");
        printf("\n7. Exit");

        printf("\n\nEnter your choice: ");
        choice = readInt("");

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                calculateMarks();
                break;

            case 7:
                saveStudents();
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}
