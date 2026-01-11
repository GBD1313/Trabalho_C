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
    char birthDate[11];
    char address[MAX_ADDRESS_LEN];
    char course[MAX_COURSE_LEN];
} Student;

void ler_cursos(char cursos[][MAX_COURSE_LEN], int *num_cursos) {
    FILE *file = fopen(coursesFilename, "r");
    if (!file) {
        perror("Erro ao abrir o arquivo de cursos");
        exit(EXIT_FAILURE);
    }

    *num_cursos = 0;
    while (fgets(cursos[*num_cursos], MAX_COURSE_LEN, file)) {
        cursos[*num_cursos][strcspn(cursos[*num_cursos], "\n")] = '\0';
        (*num_cursos)++;
    }

    fclose(file);
}

int loadStudents(const char *filename, Student students[], int maxStudents) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Erro ao abrir o arquivo %s\n", filename);
        return 0;
    }

    int count = 0;
    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), file) && count < maxStudents) {
        sscanf(line, "%d %s %s %10s %99[^\n] %9s %s", &students[count].id, students[count].firstName, students[count].lastName, students[count].birthDate, students[count].address, students[count].course);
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
        fprintf(file, "%d %s %s %s %s %s %s\n", students[i].id, students[i].firstName, students[i].lastName, students[i].birthDate, students[i].address, students[i].course);
    }

    fclose(file);
}

void insertStudent(Student students[], int *totalStudents, char cursos[][MAX_COURSE_LEN], int num_cursos) {
    if (*totalStudents >= 100) {
        printf("Numero maximo de estudantes atingido.\n");
        return;
    }

    Student newStudent;
    printf("Numero mecanografico: ");
    scanf("%d", &newStudent.id);
    getchar();

    printf("Primeiro nome: ");
    fgets(newStudent.firstName, MAX_NAME_LEN, stdin);
    newStudent.firstName[strcspn(newStudent.firstName, "\n")] = '\0';

    printf("Ultimo nome: ");
    fgets(newStudent.lastName, MAX_NAME_LEN, stdin);
    newStudent.lastName[strcspn(newStudent.lastName, "\n")] = '\0';

    printf("Data de nascimento (AAAA-MM-DD): ");
    fgets(newStudent.birthDate, 11, stdin);
    newStudent.birthDate[strcspn(newStudent.birthDate, "\n")] = '\0';
    getchar();

    printf("Morada (Rua , numero da porta e Codigo postal): ");
    fgets(newStudent.address, MAX_ADDRESS_LEN, stdin);
    newStudent.address[strcspn(newStudent.address, "\n")] = '\0';

    printf("Cursos disponiveis:\n");
    for (int i = 0; i < num_cursos; i++) {
        printf("%d. %s\n", i + 1, cursos[i]);
    }
    printf("Seleciona o curso (numero): ");
    int curso_index;
    scanf("%d", &curso_index);
    strcpy(newStudent.course, cursos[curso_index - 1]);
    getchar();

    students[*totalStudents] = newStudent;
    (*totalStudents)++;
    saveStudents(studentsFilename, students, *totalStudents);
    printf("Estudante inserido com sucesso.\n");
}

void searchByStudentNumber(Student students[], int totalStudents) {
    int targetId;
    int found = 0;

    printf("Digite o numero do estudante a pesquisar: ");
    scanf("%d", &targetId);

    printf("\nResultados da pesquisa:\n");
    printf("------------------------------------\n");

    for (int i = 0; i < totalStudents; i++) {
        if (students[i].id == targetId) {
            printf("Numero: %d | Nome Completo: %s %s | Data de Nascimento: %s | Endereco: %s | Curso: %s\n", students[i].id, students[i].firstName, students[i].lastName, students[i].birthDate, students[i].address, students[i].course);
            found = 1;
            break;
        }
    }

    printf("------------------------------------\n");

    if (!found) {
        printf("Nenhum estudante encontrado com o numero '%d'.\n", targetId);
    }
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

void showMenu() {
    printf("Menu:\n");
    printf("1. Inserir novo estudante\n");
    printf("2. Pesquisar estudante pelo primeiro nome\n");
    printf("3. Pesquisar estudante por numero mecanografico\n");
    printf("4. Sair\n");
    printf("Escolha uma opcao: ");
}

int main(void) {
    Student students[100];
    char cursos[MAX_COURSES][MAX_COURSE_LEN];
    int totalStudents = loadStudents(studentsFilename, students, 100);
    int num_cursos = 0;
    ler_cursos(cursos, &num_cursos);
    int option;

    do {
        showMenu();
        scanf("%d", &option);

        switch (option) {
            case 1:
                insertStudent(students, &totalStudents, cursos, num_cursos);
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

}