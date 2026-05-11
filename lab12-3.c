#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char author[50];
    char title[50];
    char publisher[50];
    int year;
} Book;

int compareBooks(const void *a, const void *b) {
    return strcmp(((Book*)a)->author, ((Book*)b)->author);
}

int main() {
    int choice;
    char binary_filename[] = "library.dat";

    while (1) {
        printf("\n======================= МЕНЮ =======================\n");
        printf("1. Ввести книги та зберегти у бінарний файл\n");
        printf("2. Прочитати файл, відсортувати та створити звіт\n");
        printf("0. Вихід\n");
        printf("Ваш вибір: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }

        if (choice == 0) break;

        if (choice == 1) {
            FILE *f = fopen(binary_filename, "wb");
            if (!f) {
                printf("Помилка: не вдалося створити файл!\n");
                continue;
            }

            int n;
            printf("Скільки книг ви хочете внести в базу? ");
            scanf("%d", &n);

            for (int i = 0; i < n; i++) {
                Book temp;
                printf("\n--- Книга #%d ---\n", i + 1);
                printf("Автор (без пробілів): "); scanf("%s", temp.author);
                printf("Назва (без пробілів): "); scanf("%s", temp.title);
                printf("Видавництво: ");          scanf("%s", temp.publisher);
                printf("Рік видання: ");         scanf("%d", &temp.year);

                fwrite(&temp, sizeof(Book), 1, f);
            }

            fclose(f);
            printf("\nДані успішно збережені у файлі %s\n", binary_filename);
        } 
        else if (choice == 2) {
            FILE *bin_file = fopen(binary_filename, "rb");
            if (!bin_file) {
                printf("Помилка: файл %s не знайдено!\n", binary_filename);
                continue;
            }

            fseek(bin_file, 0, SEEK_END);
            long fileSize = ftell(bin_file);
            int count = fileSize / sizeof(Book);
            rewind(bin_file);

            Book *list = malloc(count * sizeof(Book));
            fread(list, sizeof(Book), count, bin_file);
            fclose(bin_file);

            qsort(list, count, sizeof(Book), compareBooks);

            FILE *txt_report = fopen("library_report.txt", "w");
            
            printf("\n--- ВІДСОРТОВАНИЙ СПИСОК КНИГ ---\n");
            fprintf(txt_report, "ЗВІТ: Книги, відсортовані за автором\n\n");

            for (int i = 0; i < count; i++) {
                printf("Автор: %-15s | Назва: %-15s | Рік: %d\n", 
                        list[i].author, list[i].title, list[i].year);
                
                fprintf(txt_report, "Автор: %s, Назва: \"%s\", Видавництво: %s, Рік: %d\n", 
                        list[i].author, list[i].title, list[i].publisher, list[i].year);
            }

            fclose(txt_report);
            free(list);
            printf("\nРезультати сортування збережені у 'library_report.txt'\n");
        }
    }

    printf("Програму завершено. Успіхів!\n");
    return 0;
}
