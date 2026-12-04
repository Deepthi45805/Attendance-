/* Student Attendance Management System - beginner C project */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_ENTRIES 10000
#define NAME_LENGTH 50
#define DATE_LENGTH 11

struct Student {
    int rollNumber;
    char name[NAME_LENGTH];
};

struct AttendanceEntry {
    char date[DATE_LENGTH];
    int rollNumber;
    char status;
};

struct Student students[MAX_STUDENTS];
struct AttendanceEntry entries[MAX_ENTRIES];
int studentCount = 0;
int entryCount = 0;

void readLine(char text[], int size);
int readInteger(char prompt[]);
void displayMenu(void);
int isLeapYear(int year);
int isValidDate(char date[]);
int findStudent(int rollNumber);
int findEntry(int rollNumber, char date[]);
int readStatus(void);
void loadData(void);
void saveData(void);
void addStudent(void);
void markAttendance(void);
void showStudentPercentage(int studentIndex);
void studentPercentage(void);
void listDefaulters(void);
void editEntry(void);
void dateReport(void);
void playMenu(void);

int main(void) {
    loadData();
    playMenu();
    saveData();
    printf("Data saved. Goodbye.\n");
    return 0;
}

/* Read one line from the keyboard. */
void readLine(char text[], int size) {
    int length;
    int ch;

    if (fgets(text, size, stdin) == NULL) {
        printf("\nInput ended. Goodbye.\n");
        exit(0);
    }

    length = (int)strlen(text);
    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
    } else if (!feof(stdin)) {
        ch = getchar();
        if (ch != '\n' && ch != EOF) {
            while (ch != '\n' && ch != EOF) ch = getchar();
            text[0] = '\0';
            printf("Input is too long. Please try again.\n");
        }
    }
}

/* Read a whole number from one line. */
int readInteger(char prompt[]) {
    char line[100];
    int number;
    char extra;

    while (1) {
        printf("%s", prompt);
        readLine(line, sizeof(line));
        if (sscanf(line, "%d %c", &number, &extra) == 1) return number;
        printf("Invalid input. Please enter a whole number.\n");
    }
}

void displayMenu(void) {
    printf("\n===== STUDENT ATTENDANCE =====\n");
    printf("1. Add student\n");
    printf("2. Mark attendance\n");
    printf("3. Student percentage\n");
    printf("4. Defaulter list\n");
    printf("5. Edit entry\n");
    printf("6. Date report\n");
    printf("0. Exit\n");
}

int isLeapYear(int year) {
    if (year % 400 == 0) return 1;
    if (year % 100 == 0) return 0;
    if (year % 4 == 0) return 1;
    return 0;
}

/* Check the DD-MM-YYYY format and make sure the date exists. */
int isValidDate(char date[]) {
    int day, month, year;
    int daysInMonth[12] = {31, 28, 31, 30, 31, 30,
                           31, 31, 30, 31, 30, 31};
    int i;

    if (strlen(date) != 10) return 0;
    if (date[2] != '-' || date[5] != '-') return 0;

    for (i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && (date[i] < '0' || date[i] > '9')) return 0;
    }

    day = (date[0] - '0') * 10 + (date[1] - '0');
    month = (date[3] - '0') * 10 + (date[4] - '0');
    year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 +
           (date[8] - '0') * 10 + (date[9] - '0');

    if (year < 1 || month < 1 || month > 12) return 0;
    if (month == 2 && isLeapYear(year)) daysInMonth[1] = 29;
    if (day < 1 || day > daysInMonth[month - 1]) return 0;
    return 1;
}

int findStudent(int rollNumber) {
    int i;
    for (i = 0; i < studentCount; i++) {
        if (students[i].rollNumber == rollNumber) return i;
    }
    return -1;
}

int findEntry(int rollNumber, char date[]) {
    int i;
    for (i = 0; i < entryCount; i++) {
        if (entries[i].rollNumber == rollNumber &&
            strcmp(entries[i].date, date) == 0) return i;
    }
    return -1;
}

int readStatus(void) {
    char line[100];
    char status;

    while (1) {
        printf("Status (P/A): ");
        readLine(line, sizeof(line));
        if (strlen(line) == 1) {
            status = line[0];
            if (status == 'p') status = 'P';
            if (status == 'a') status = 'A';
            if (status == 'P' || status == 'A') return status;
        }
        printf("Invalid entry. Enter P or A.\n");
    }
}

void loadData(void) {
    FILE *file;

    file = fopen("students.txt", "r");
    if (file != NULL) {
        while (studentCount < MAX_STUDENTS &&
               fscanf(file, "%d|%49[^\n]\n",
                      &students[studentCount].rollNumber,
                      students[studentCount].name) == 2) {
            studentCount++;
        }
        fclose(file);
    }

    file = fopen("attendance.txt", "r");
    if (file != NULL) {
        while (entryCount < MAX_ENTRIES &&
               fscanf(file, "%10[^|]|%d| %c\n",
                      entries[entryCount].date,
                      &entries[entryCount].rollNumber,
                      &entries[entryCount].status) == 3) {
            if (isValidDate(entries[entryCount].date) &&
                findStudent(entries[entryCount].rollNumber) >= 0 &&
                (entries[entryCount].status == 'P' || entries[entryCount].status == 'A')) {
                entryCount++;
            }
        }
        fclose(file);
    }
}

void saveData(void) {
    FILE *file;
    int i;

    file = fopen("students.txt", "w");
    if (file == NULL) {
        printf("Could not save students.txt.\n");
        return;
    }
    for (i = 0; i < studentCount; i++) {
        fprintf(file, "%d|%s\n", students[i].rollNumber, students[i].name);
    }
    fclose(file);

    file = fopen("attendance.txt", "w");
    if (file == NULL) {
        printf("Could not save attendance.txt.\n");
        return;
    }
    for (i = 0; i < entryCount; i++) {
        fprintf(file, "%s|%d|%c\n", entries[i].date,
                entries[i].rollNumber, entries[i].status);
    }
    fclose(file);
}

void addStudent(void) {
    int rollNumber;
    char name[NAME_LENGTH];
    int i;
    int hasLetter;
    int validName;

    if (studentCount == MAX_STUDENTS) {
        printf("Student list is full.\n");
        return;
    }

    rollNumber = readInteger("Enter roll number: ");
    if (rollNumber <= 0) {
        printf("Roll number must be positive.\n");
        return;
    }
    if (findStudent(rollNumber) >= 0) {
        printf("That roll number is already in use.\n");
        return;
    }

    while (1) {
        printf("Enter student name: ");
        readLine(name, sizeof(name));
        hasLetter = 0;
        validName = 1;
        for (i = 0; name[i] != '\0'; i++) {
            if (name[i] != ' ' && name[i] != '\t') hasLetter = 1;
            if (name[i] == '|') validName = 0;
        }
        if (hasLetter && validName) break;
        printf("Enter a name without the | character.\n");
    }

    students[studentCount].rollNumber = rollNumber;
    strcpy(students[studentCount].name, name);
    studentCount++;
    saveData();
    printf("Student %d %s added.\n", rollNumber, name);
}

void markAttendance(void) {
    char date[DATE_LENGTH];
    int i;

    if (studentCount == 0) {
        printf("Add students before marking attendance.\n");
        return;
    }
    if (entryCount + studentCount > MAX_ENTRIES) {
        printf("Attendance list is full.\n");
        return;
    }

    printf("Enter date (DD-MM-YYYY): ");
    readLine(date, sizeof(date));
    if (!isValidDate(date)) {
        printf("Invalid date.\n");
        return;
    }

    for (i = 0; i < entryCount; i++) {
        if (strcmp(entries[i].date, date) == 0) {
            printf("Attendance for %s is already recorded. Use Edit to change it.\n", date);
            return;
        }
    }

    for (i = 0; i < studentCount; i++) {
        printf("%s (roll %d)\n", students[i].name, students[i].rollNumber);
        entries[entryCount].rollNumber = students[i].rollNumber;
        strcpy(entries[entryCount].date, date);
        entries[entryCount].status = readStatus();
        entryCount++;
    }

    saveData();
    printf("Attendance saved for %s (%d students).\n", date, studentCount);
}

void showStudentPercentage(int studentIndex) {
    int i;
    int classesHeld = 0;
    int classesAttended = 0;
    double percentage;

    for (i = 0; i < entryCount; i++) {
        if (entries[i].rollNumber == students[studentIndex].rollNumber) {
            classesHeld++;
            if (entries[i].status == 'P') classesAttended++;
        }
    }

    if (classesHeld == 0) {
        printf("%s | No classes recorded | Percentage: N/A\n",
               students[studentIndex].name);
        return;
    }

    percentage = classesAttended * 100.0 / classesHeld;
    printf("%s | Attended %d of %d classes | %.2f%%\n",
           students[studentIndex].name, classesAttended, classesHeld, percentage);
    if (percentage < 75.0) printf("Below 75%% minimum.\n");
    else printf("Not a defaulter.\n");
}

void studentPercentage(void) {
    int rollNumber = readInteger("Enter roll number: ");
    int index = findStudent(rollNumber);

    if (index < 0) {
        printf("Student not found.\n");
        return;
    }
    showStudentPercentage(index);
}

void listDefaulters(void) {
    int i, j;
    int classesHeld;
    int classesAttended;
    int defaulterCount = 0;
    double percentage;

    printf("\nBelow 75%%:\n");
    for (i = 0; i < studentCount; i++) {
        classesHeld = 0;
        classesAttended = 0;
        for (j = 0; j < entryCount; j++) {
            if (entries[j].rollNumber == students[i].rollNumber) {
                classesHeld++;
                if (entries[j].status == 'P') classesAttended++;
            }
        }
        if (classesHeld > 0) {
            percentage = classesAttended * 100.0 / classesHeld;
            if (percentage < 75.0) {
                printf("%s | Attended %d of %d classes | %.2f%%\n",
                       students[i].name, classesAttended, classesHeld, percentage);
                defaulterCount++;
            }
        }
    }

    if (defaulterCount == 0) printf("No defaulters found.\n");
    else printf("%d defaulter(s) found.\n", defaulterCount);
}

void editEntry(void) {
    int rollNumber = readInteger("Enter roll number: ");
    int studentIndex = findStudent(rollNumber);
    char date[DATE_LENGTH];
    int entryIndex;
    char status;

    if (studentIndex < 0) {
        printf("Student not found.\n");
        return;
    }

    printf("Enter date (DD-MM-YYYY): ");
    readLine(date, sizeof(date));
    if (!isValidDate(date)) {
        printf("Invalid date.\n");
        return;
    }

    entryIndex = findEntry(rollNumber, date);
    if (entryIndex < 0) {
        printf("No attendance entry for that student and date.\n");
        return;
    }

    status = readStatus();
    entries[entryIndex].status = status;
    saveData();
    printf("Entry updated: %s, %s = %c.\n",
           students[studentIndex].name, date, status);
    showStudentPercentage(studentIndex);
}

void dateReport(void) {
    char date[DATE_LENGTH];
    int i;
    int found = 0;
    int presentCount = 0;
    int absentCount = 0;

    printf("Enter date (DD-MM-YYYY): ");
    readLine(date, sizeof(date));
    if (!isValidDate(date)) {
        printf("Invalid date.\n");
        return;
    }

    for (i = 0; i < entryCount; i++) {
        if (strcmp(entries[i].date, date) == 0) {
            found = 1;
            if (entries[i].status == 'P') presentCount++;
            else absentCount++;
        }
    }
    if (!found) {
        printf("No attendance recorded for %s.\n", date);
        return;
    }

    printf("Present: ");
    if (presentCount == 0) printf("None");
    else {
        int printed = 0;
        for (i = 0; i < entryCount; i++) {
            if (strcmp(entries[i].date, date) == 0 && entries[i].status == 'P') {
                if (printed) printf(", ");
                printf("%s", students[findStudent(entries[i].rollNumber)].name);
                printed = 1;
            }
        }
    }

    printf("\nAbsent: ");
    if (absentCount == 0) printf("None");
    else {
        int printed = 0;
        for (i = 0; i < entryCount; i++) {
            if (strcmp(entries[i].date, date) == 0 && entries[i].status == 'A') {
                if (printed) printf(", ");
                printf("%s", students[findStudent(entries[i].rollNumber)].name);
                printed = 1;
            }
        }
    }
    printf("\n");
}

void playMenu(void) {
    int choice;

    while (1) {
        displayMenu();
        choice = readInteger("Choose an option: ");

        switch (choice) {
            case 1: addStudent(); break;
            case 2: markAttendance(); break;
            case 3: studentPercentage(); break;
            case 4: listDefaulters(); break;
            case 5: editEntry(); break;
            case 6: dateReport(); break;
            case 0: return;
            default: printf("Choose a number from 0 to 6.\n");
        }
    }
}
