#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int year;
    char leader[30];        
    double diameter;        
    int frequency;          
} Project;

void clear_buffer() {
    while (getchar() != '\n');
}

void sortProjects(Project *list, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (list[j].year > list[j + 1].year) {
                Project temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}

int main() {
    int choice;
    int n = 3;

    Project *list = (Project*)malloc(n * sizeof(Project));

    list[0].year = 1960;
    strcpy(list[0].leader, "Дрейк");
    list[0].diameter = 26;
    list[0].frequency = 1420;

    list[1].year = 1970;
    strcpy(list[1].leader, "Троїцький");
    list[1].diameter = 14;
    list[1].frequency = 1875;

    list[2].year = 1978;
    strcpy(list[2].leader, "Хоровиць");
    list[2].diameter = 300;
    list[2].frequency = 1665;

    while (1) {
        printf("\n--- Меню: Завдання (Проекти сигналів) ---\n");
        printf("1. Вивести відсортовану таблицю\n");
        printf("0. Вихід\n");
        printf("Ваш вибір: ");

        if (scanf("%d", &choice) != 1) {
            clear_buffer();
            printf("Помилка: введіть цифру!\n");
            continue;
        }

        if (choice == 0) break;

        if (choice == 1) {
            sortProjects(list, n);

            printf("\nПошук штучних сигналів\n");
            printf("----------------------------------------------------------------------------\n");
            printf("| %-4s | %-17s | %-18s | %-14s |\n", 
                   "Рік", "Науковий керівник", "Діаметр антени (м)", "Частота (МГц)");
            printf("----------------------------------------------------------------------------\n");

            for (int i = 0; i < n; i++) {
                printf("| %-4d | %-17s | %-18.1f | %-14d |\n", 
                       list[i].year, 
                       list[i].leader, 
                       list[i].diameter, 
                       list[i].frequency);
            }
            printf("----------------------------------------------------------------------------\n");
            printf("Зауваження: спостерігались об'єкти від 2 зірок до декількох галактик\n");
        } else {
            printf("Такого пункту немає.\n");
        }
    }

    free(list);
    return 0;
}