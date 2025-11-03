#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_STUDENTS 50
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    int grades[5];
    float average;
} Student;

void addStudent(Student students[], int *count);
void showStudents(Student students[], int count);
void searchStudent(Student students[], int count);
void calcClassAverage(Student students[], int count);

int main() {
    Student students[MAX_STUDENTS];
    int count = 0;
    int option;

    printf("Vitej v Studentske Databazi!\n");

    while (1) {
        printf("\n=============================\n");
        printf("1 Pridat studenta\n");
        printf("2 Zobrazit vsechny studenty\n");
        printf("3 Vyhledat studenta podle jmena\n");
        printf("4 Spocitat prumer cele tridy\n");
        printf("5 Ukoncit program\n");
        printf("=============================\n");
        printf("Zadej moznost: ");
        scanf("%d", &option);
        getchar(); // pro odstraneni \n po scanf

        switch (option) {
            case 1:
                addStudent(students, &count);
                break;
            case 2:
                showStudents(students, count);
                break;
            case 3:
                searchStudent(students, count);
                break;
            case 4:
                calcClassAverage(students, count);
                break;
            case 5:
                printf("Konec programu. Diky za pouziti!\n");
                return 0;
            default:
                printf("Neplatna volba! Zkus znovu.\n");
        }
    }
}

// Přidání nového studenta
void addStudent(Student students[], int *count) {
    if (*count >= MAX_STUDENTS) {
        printf("Nelze pridat vice studentu!\n");
        return;
    }

    Student s;
    printf("Zadej jmeno studenta: ");
    fgets(s.name, NAME_LENGTH, stdin);
    s.name[strcspn(s.name, "\n")] = '\0'; // odstraní \n

    int sum = 0;
    printf("Zadej 5 znamek oddelenych mezerou: ");
    for (int i = 0; i < 5; i++) {
        scanf("%d", &s.grades[i]);
        sum += s.grades[i];
    }
    getchar(); // odstranění \n
    s.average = sum / 5.0f;

    students[*count] = s;
    (*count)++;

    printf("Student %s pridan! (prumer: %.2f)\n", s.name, s.average);
}

// Výpis všech studentů
void showStudents(Student students[], int count) {
    if (count == 0) {
        printf("📭 Zatim zadni studenti!\n");
        return;
    }

    printf("\n--- Seznam studentu ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - prumer: %.2f\n", i + 1, students[i].name, students[i].average);
    }
}

// Vyhledání studenta
void searchStudent(Student students[], int count) {
    if (count == 0) {
        printf("Neni koho hledat!\n");
        return;
    }

    char hledaneJmeno[NAME_LENGTH];
    printf("Zadej jmeno k vyhledani: ");
    fgets(hledaneJmeno, NAME_LENGTH, stdin);
    hledaneJmeno[strcspn(hledaneJmeno, "\n")] = '\0';

    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].name, hledaneJmeno) == 0) {
            printf("Nalezen: %s (prumer: %.2f)\n", students[i].name, students[i].average);
            return;
        }
    }
    printf("Student '%s' nebyl nalezen.\n", hledaneJmeno);
}

// Průměr celé třídy
void calcClassAverage(Student students[], int count) {
    if (count == 0) {
        printf("Zadni studenti, nelze pocitat prumer!\n");
        return;
    }

    float sum = 0;
    for (int i = 0; i < count; i++) {
        sum += students[i].average;
    }
    printf("Prumer tridy: %.2f\n", sum / count);
}
