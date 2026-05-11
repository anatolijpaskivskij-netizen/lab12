#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day, month, year;
} Date;

typedef struct {
    int acc_num;        
    char name[40];         
    float deposit;        
    Date op_date;         
    int ops_count;         
} BankClient;

void clear_kb() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    int choice, n = 0;
    BankClient *list = NULL;

    while (1) {
    printf("\n--- Меню: Банківські клієнти ---\n");
    printf("1. Ввести дані про клієнтів\n");
    printf("2. Вивести всіх клієнтів (сортування за рахунком)\n");
    printf("3. Знайти клієнтів з макс. кількістю операцій\n");
    printf("0. Вихід\n");
    printf("Вибір: ");
    if (scanf("%d", &choice) != 1) { 
        clear_kb(); 
        printf("Помилка! Введіть число.\n");
        continue; 
    }
    clear_kb();

    if (choice == 0) break;

    switch (choice) {
    case 1:
        printf("Скільки клієнтів додати? ");
        if (scanf("%d", &n) != 1) { clear_kb(); break; }
        clear_kb();

        list = (BankClient*)realloc(list, n * sizeof(BankClient));
                
        for (int i = 0; i < n; i++) {
        printf("\n--- Клієнт #%d ---\n", i + 1);
                    
        printf("№ рахунку: ");
        scanf("%d", &list[i].acc_num);
        clear_kb();

        printf("Прізвище та ініціали: ");
        fgets(list[i].name, 40, stdin);
        list[i].name[strcspn(list[i].name, "\n")] = 0;

        printf("Сума вкладу: ");
        scanf("%f", &list[i].deposit);
        clear_kb();

        printf("Дата операції (день місяць рік через пробіл): ");

        if (scanf("%d %d %d", &list[i].op_date.day, &list[i].op_date.month, &list[i].op_date.year) != 3) {
        printf("Помилка вводу дати! Використовуйте пробіли.\n");
        clear_kb();
    }
        clear_kb();

        printf("Кількість операцій: ");
        scanf("%d", &list[i].ops_count);
        clear_kb();
    }
    break;

    case 2:
    if (n == 0 || list == NULL) { printf("Масив порожній!\n"); break; }
    
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (list[j].acc_num > list[j + 1].acc_num) {
                BankClient temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
    printf("| %-10s | %-15s | %-10s | %-12s | %-8s |\n", "Рахунок", "Прізвище", "Вклад", "Дата", "Опер.");
    printf("--------------------------------------------------------------------------\n");

        for (int i = 0; i < n; i++) {
        printf("| %-10d | %-15s | %-10.2f | %02d.%02d.%-6d | %-8d |\n",
        list[i].acc_num, 
        list[i].name, 
        list[i].deposit,
        list[i].op_date.day, 
        list[i].op_date.month, 
        list[i].op_date.year,
        list[i].ops_count);
    }

    break;

    case 3:
        if (n == 0 || list == NULL) { printf("Спочатку введіть дані!\n"); break; }
            int max_ops = list[0].ops_count;
            for (int i = 1; i < n; i++) {
            if (list[i].ops_count > max_ops) max_ops = list[i].ops_count;
            }
                
            printf("\nКлієнти з макс. кількістю операцій (%d):\n", max_ops);
            for (int i = 0; i < n; i++) {
            if (list[i].ops_count == max_ops) {
            printf("- %s (Рахунок: %d)\n", list[i].name, list[i].acc_num);
            }
    }
    break;
            
    default:
        printf("Невірний вибір!\n");
        }
    }

    if (list != NULL) free(list);
    return 0;
}