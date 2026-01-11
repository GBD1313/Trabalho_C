#include <stdio.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_ADDRESS_LEN 100
#define MAX_LINE_LEN 256

char *filename = "estudantes.txt";

typedef struct {
    int id;
    char firstName[MAX_NAME_LEN];
    char lastName[MAX_NAME_LEN];
    char birthDate[11];
    char address[MAX_ADDRESS_LEN];
    char postalCode[10];
} Student;

int loadStudentsNames(const char *filename, Student students[], int maxStudents) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Erro ao abrir o arquivo %s\n", filename);
        return 0;
    }

    int count = 0;
    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), file) && count < maxStudents) {
        sscanf(line, "%d %s %s", &students[count].id, students[count].firstName, students[count].lastName);
        count++;
    }

    fclose(file);
    return count;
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
            printf("Numero: %d | Nome Completo: %s %s \n", students[i].id, students[i].firstName, students[i].lastName);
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
    int totalStudents = loadStudentsNames(filename, students, 100);
    searchByFirstName(students, totalStudents);
}