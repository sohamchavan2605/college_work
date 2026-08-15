#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LEN 50
#define FILE_NAME "students.dat"

// ─── Data Structure ───────────────────────────────────────────────────────────

typedef struct {
    int    id;
    char   name[NAME_LEN];
    int    age;
    float  marks[5];   // marks for 5 subjects
    float  average;
    char   grade;
} Student;

// ─── Globals ──────────────────────────────────────────────────────────────────

Student students[MAX_STUDENTS];
int     count = 0;

// ─── Helper Functions ─────────────────────────────────────────────────────────

char calcGrade(float avg) {
    if (avg >= 90) return 'A';
    if (avg >= 75) return 'B';
    if (avg >= 60) return 'C';
    if (avg >= 45) return 'D';
    return 'F';
}

float calcAverage(float marks[], int n) {
    float sum = 0;
    for (int i = 0; i < n; i++) sum += marks[i];
    return sum / n;
}

void clearBuffer() {
    while (getchar() != '\n');
}

void printLine() {
    printf("─────────────────────────────────────────────────────────────\n");
}

// ─── Core Operations ──────────────────────────────────────────────────────────

void addStudent() {
    if (count >= MAX_STUDENTS) {
        printf("  [!] Maximum student limit reached.\n");
        return;
    }

    Student s;
    printf("\n  Enter Student ID   : ");
    scanf("%d", &s.id);
    clearBuffer();

    // Check duplicate ID
    for (int i = 0; i < count; i++) {
        if (students[i].id == s.id) {
            printf("  [!] Student with ID %d already exists.\n", s.id);
            return;
        }
    }

    printf("  Enter Name         : ");
    fgets(s.name, NAME_LEN, stdin);
    s.name[strcspn(s.name, "\n")] = '\0';

    printf("  Enter Age          : ");
    scanf("%d", &s.age);

    printf("  Enter marks for 5 subjects (out of 100):\n");
    for (int i = 0; i < 5; i++) {
        printf("    Subject %d : ", i + 1);
        scanf("%f", &s.marks[i]);
        // clamp
        if (s.marks[i] < 0)   s.marks[i] = 0;
        if (s.marks[i] > 100) s.marks[i] = 100;
    }

    s.average = calcAverage(s.marks, 5);
    s.grade   = calcGrade(s.average);

    students[count++] = s;
    printf("\n  [✓] Student added successfully! Average: %.2f | Grade: %c\n",
           s.average, s.grade);
}

void displayAll() {
    if (count == 0) {
        printf("\n  [!] No students found.\n");
        return;
    }
    printf("\n");
    printLine();
    printf("  %-5s %-20s %-5s %-8s %-7s\n", "ID", "Name", "Age", "Average", "Grade");
    printLine();
    for (int i = 0; i < count; i++) {
        printf("  %-5d %-20s %-5d %-8.2f %-7c\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].average,
               students[i].grade);
    }
    printLine();
}

void searchStudent() {
    int id;
    printf("\n  Enter Student ID to search: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            Student *s = &students[i];
            printf("\n");
            printLine();
            printf("  Student Details\n");
            printLine();
            printf("  ID      : %d\n",   s->id);
            printf("  Name    : %s\n",   s->name);
            printf("  Age     : %d\n",   s->age);
            printf("  Marks   : ");
            for (int j = 0; j < 5; j++)
                printf("%.1f  ", s->marks[j]);
            printf("\n");
            printf("  Average : %.2f\n", s->average);
            printf("  Grade   : %c\n",   s->grade);
            printLine();
            return;
        }
    }
    printf("\n  [!] Student with ID %d not found.\n", id);
}

void updateStudent() {
    int id;
    printf("\n  Enter Student ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            Student *s = &students[i];
            clearBuffer();
            printf("  New Name (current: %s): ", s->name);
            fgets(s->name, NAME_LEN, stdin);
            s->name[strcspn(s->name, "\n")] = '\0';

            printf("  New Age  (current: %d): ", s->age);
            scanf("%d", &s->age);

            printf("  New marks for 5 subjects:\n");
            for (int j = 0; j < 5; j++) {
                printf("    Subject %d : ", j + 1);
                scanf("%f", &s->marks[j]);
                if (s->marks[j] < 0)   s->marks[j] = 0;
                if (s->marks[j] > 100) s->marks[j] = 100;
            }
            s->average = calcAverage(s->marks, 5);
            s->grade   = calcGrade(s->average);

            printf("\n  [✓] Student updated. Average: %.2f | Grade: %c\n",
                   s->average, s->grade);
            return;
        }
    }
    printf("\n  [!] Student with ID %d not found.\n", id);
}

void deleteStudent() {
    int id;
    printf("\n  Enter Student ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            char confirm;
            printf("  Delete '%s'? (y/n): ", students[i].name);
            clearBuffer();
            scanf("%c", &confirm);
            if (confirm == 'y' || confirm == 'Y') {
                for (int j = i; j < count - 1; j++)
                    students[j] = students[j + 1];
                count--;
                printf("  [✓] Student deleted successfully.\n");
            } else {
                printf("  [!] Deletion cancelled.\n");
            }
            return;
        }
    }
    printf("\n  [!] Student with ID %d not found.\n", id);
}

void showToppers() {
    if (count == 0) {
        printf("\n  [!] No students found.\n");
        return;
    }

    // Simple selection sort by average (descending)
    Student sorted[MAX_STUDENTS];
    memcpy(sorted, students, count * sizeof(Student));
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (sorted[j].average > sorted[i].average) {
                Student tmp = sorted[i];
                sorted[i]   = sorted[j];
                sorted[j]   = tmp;
            }
        }
    }

    int show = count < 5 ? count : 5;
    printf("\n  ── Top %d Students ──\n\n", show);
    printf("  %-5s %-20s %-8s %-7s\n", "Rank", "Name", "Average", "Grade");
    printLine();
    for (int i = 0; i < show; i++) {
        printf("  %-5d %-20s %-8.2f %-7c\n",
               i + 1, sorted[i].name, sorted[i].average, sorted[i].grade);
    }
    printLine();
}

void saveToFile() {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (!fp) { printf("  [!] Could not open file for writing.\n"); return; }
    fwrite(&count, sizeof(int), 1, fp);
    fwrite(students, sizeof(Student), count, fp);
    fclose(fp);
    printf("  [✓] %d record(s) saved to '%s'.\n", count, FILE_NAME);
}

void loadFromFile() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) { printf("  [!] No saved file found.\n"); return; }
    fread(&count, sizeof(int), 1, fp);
    fread(students, sizeof(Student), count, fp);
    fclose(fp);
    printf("  [✓] %d record(s) loaded from '%s'.\n", count, FILE_NAME);
}

// ─── Menu ─────────────────────────────────────────────────────────────────────

void showMenu() {
    printf("\n");
    printLine();
    printf("        STUDENT MANAGEMENT SYSTEM\n");
    printLine();
    printf("  1. Add Student\n");
    printf("  2. Display All Students\n");
    printf("  3. Search Student\n");
    printf("  4. Update Student\n");
    printf("  5. Delete Student\n");
    printf("  6. Show Top 5 Students\n");
    printf("  7. Save to File\n");
    printf("  8. Load from File\n");
    printf("  0. Exit\n");
    printLine();
    printf("  Enter your choice: ");
}

// ─── Main ─────────────────────────────────────────────────────────────────────

int main() {
    int choice;

    printf("\n  Welcome to the Student Management System!\n");
    loadFromFile();  // auto-load on startup

    while (1) {
        showMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent();    break;
            case 2: displayAll();    break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: showToppers();   break;
            case 7: saveToFile();    break;
            case 8: loadFromFile();  break;
            case 0:
                saveToFile();
                printf("\n  Goodbye!\n\n");
                return 0;
            default:
                printf("\n  [!] Invalid choice. Try again.\n");
        }
    }
}