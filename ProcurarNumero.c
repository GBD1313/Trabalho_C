#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_ADDRESS_LEN 100
#define MAX_COURSE_LEN 50
#define MAX_LINE_LEN 256
#define MAX_COURSES 50

char *studentsFilename = "alunos.txt";
char *coursesFilename = "cursos.txt";

typedef struct {
    int id;
    char firstName[MAX_NAME_LEN];
    char lastName[MAX_NAME_LEN];
    char birthDate[11]; // formato aaaa-mm-dd
    char address[MAX_ADDRESS_LEN];
    char postalCode[10];
    char course[MAX_COURSE_LEN];
} Student;

int loadStudents(const char *filename, Student students[], int maxStudents) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Erro ao abrir o arquivo %s\n", filename);
        return 0;
    }

    int count = 0;
    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), file) && count < maxStudents) {
        sscanf(line, "%d %s %s %10s %99[^\n] %9s %s", &students[count].id, students[count].firstName, students[count].lastName, students[count].birthDate, students[count].address, students[count].postalCode, students[count].course);
        count++;
    }

    fclose(file);
    return count;
}

int loadCourses(const char *filename, char courses[][MAX_COURSE_LEN], int maxCourses) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Erro ao abrir o arquivo %s\n", filename);
        return 0;
    }

    int count = 0;
    char line[MAX_COURSE_LEN];
    while (fgets(line, sizeof(line), file) && count < maxCourses) {
        line[strcspn(line, "\n")] = 0; // Remove newline character
        strcpy(courses[count], line);
        count++;
    }

    fclose(file);
    return count;
}

void saveStudents(const char *filename, Student students[], int totalStudents) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Erro ao abrir o arquivo %s\n", filename);
        return;
    }

    for (int i = 0; i < totalStudents; i++) {
        fprintf(file, "%d %s %s %s %s %s %s\n", students[i].id, students[i].firstName, students[i].lastName, students[i].birthDate, students[i].address, students[i].postalCode, students[i].course);
    }

    fclose(file);
}

void insertStudent(Student students[], int *totalStudents, char courses[][MAX_COURSE_LEN], int totalCourses) {
    if (*totalStudents >= 100) {
        printf("Número máximo de estudantes atingido.\n");
        return;
    }

    Student newStudent;
    printf("Digite o número mecanográfico: ");
    scanf("%d", &newStudent.id);
    printf("Digite o primeiro nome: ");
    scanf("%s", newStudent.firstName);
    printf("Digite o último nome: ");
    scanf("%s", newStudent.lastName);
    printf("Digite a data de nascimento (aaaa-mm-dd): ");
    scanf("%s", newStudent.birthDate);
    printf("Digite o endereço: ");
    scanf(" %[^\n]", newStudent.address);
    printf("Digite o código postal: ");
    scanf("%s", newStudent.postalCode);

    printf("Cursos disponíveis:\n");
    for (int i = 0; i < totalCourses; i++) {
        printf("%d. %s\n", i + 1, courses[i]);
    }
    printf("Escolha o curso (número): ");
    int courseIndex;
    scanf("%d", &courseIndex);
    getchar(); // Limpa o buffer do stdin
    strcpy(newStudent.course, courses[courseIndex - 1]);

    students[*totalStudents] = newStudent;
    (*totalStudents)++;
    saveStudents(studentsFilename, students, *totalStudents);
    printf("Estudante inserido com sucesso.\n");
}

void searchByStudentNumber(Student students[], int totalStudents) {
    int targetId;
    int found = 0;

    printf("Digite o número do estudante a pesquisar: ");
    scanf("%d", &targetId);

    printf("\nResultados da pesquisa:\n");
    printf("------------------------------------\n");

    for (int i = 0; i < totalStudents; i++) {
        if (students[i].id == targetId) {
            printf("Numero: %d | Nome Completo: %s %s | Data de Nascimento: %s | Endereço: %s | Código Postal: %s | Curso: %s\n", students[i].id, students[i].firstName, students[i].lastName, students[i].birthDate, students[i].address, students[i].postalCode, students[i].course);
            found = 1;
            break;
        }
    }

    printf("------------------------------------\n");

    if (!found) {
        printf("Nenhum estudante encontrado com o número '%d'.\n", targetId);
    }
}

void showMenu() {
    printf("Menu:\n");
    printf("1. Inserir novo estudante\n");
    printf("2. Pesquisar estudante pelo primeiro nome\n");
    printf("3. Pesquisar estudante por número mecanográfico\n");
    printf("4. Sair\n");
    printf("Escolha uma opção: ");
}

void searchByFirstName(Student students[], int totalStudents) {
    char targetFirstName[MAX_NAME_LEN];
    int count = 0;

    printf("Digite o primeiro nome a pesquisar: ");
    scanf("%s", targetFirstName);

    printf("\nResultados da pesquisa:\n");
    printf("------------------------------------\n");

    for (int i = 0; i < totalStudents; i++) {
        if (strcmp(students[i].firstName, targetFirstName) == 0) {
            printf("Numero: %d | Nome Completo: %s %s\n", students[i].id, students[i].firstName, students[i].lastName);
            count++;
        }
    }

    printf("------------------------------------\n");
    printf("Total de resultados encontrados: %d\n", count);

    if (count == 0) {
        printf("Nenhum estudante encontrado com o primeiro nome '%s'.\n", targetFirstName);
    }
}

int main() {
    Student students[100];
    char courses[100][MAX_COURSE_LEN];
    int totalStudents = loadStudents(studentsFilename, students, 100);
    int totalCourses = loadCourses(coursesFilename, courses, 100);
    int option;

    do {
        showMenu();
        scanf("%d", &option);

        switch (option) {
            case 1:
                insertStudent(students, &totalStudents, courses, totalCourses);
                break;
            case 2:
                searchByFirstName(students, totalStudents);
                break;
            case 3:
                searchByStudentNumber(students, totalStudents);
                break;
            case 4:
                printf("Saindo...\n");
                break;
            default:
                printf("Opção inválida. Tente novamente.\n");
        }
    } while (option != 4);

    return 0;
}