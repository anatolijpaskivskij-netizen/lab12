#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int year;
    char leader[30];        
    double diameter;        
    int frequency;          
} Project;

typedef struct {
    Project *list;
    int n;
} Table;

void clear_buffer() {
    while (getchar() != '\n');
}

int main() {
    int choice;
    
    Table myTable;
    myTable.n = 3;
    myTable.list = (Project*)malloc(myTable.n * sizeof(Project));

    myTable.list[0].year = 1960;
    strcpy(myTable.list[0].leader, "Дрейк");
    myTable.list[0].diameter = 26;
    myTable.list[0].frequency = 1420;

    myTable.list[1].year = 1970;
    strcpy(myTable.list[1].leader, "Троїцький");
    myTable.list[1].diameter = 14;
    myTable.list[1].frequency = 1875;

    myTable.list[2].year = 1978;
    strcpy(myTable.list[2].leader, "Хоровиць");
    myTable.list[2].diameter = 300;
    myTable.list[2].frequency = 1665;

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
            for (int i = 0; i < myTable.n - 1; i++) {
                for (int j = 0; j < myTable.n - i - 1; j++) {
                    if (myTable.list[j].year > myTable.list[j + 1].year) {
                        Project temp = myTable.list[j];
                        myTable.list[j] = myTable.list[j + 1];
                        myTable.list[j + 1] = temp;
                    }
                }
            }

            printf("\nПошук штучних сигналів\n");
            printf("----------------------------------------------------------------------------\n");
            printf("| %-4s | %-17s | %-18s | %-14s |\n", 
                   "Рік", "Науковий керівник", "Діаметр антени (м)", "Частота (МГц)");
            printf("----------------------------------------------------------------------------\n");

            for (int i = 0; i < myTable.n; i++) {
                printf("| %-4d | %-17s | %-18.1f | %-14d |\n", 
                       myTable.list[i].year, 
                       myTable.list[i].leader, 
                       myTable.list[i].diameter, 
                       myTable.list[i].frequency);
            }
            printf("----------------------------------------------------------------------------\n");
            printf("Примітка: спостерігались об'єкти від 2 зірок до декількох галактик\n");

        } else {
            printf("Такого пункту немає.\n");
        }
    }

    free(myTable.list);
    return 0;
}