#include <stdio.h>
#include <iostream>
#include <string.h>
using namespace std;

struct country {
    char name[100];
    char language[100];
    char currency[100];
    double rate;
};

// Ввод одной записи
void inputCountry(country& c) {
    printf("\nНазвание государства: ");
    scanf(" %99[^\n]", c.name);

    printf("Государственный язык: ");
    scanf(" %99[^\n]", c.language);

    printf("Денежная единица: ");
    scanf(" %99[^\n]", c.currency);

    printf("Курс относительно доллара: ");
    scanf("%lf", &c.rate);
}

// Создание файла
void createFile() {
    FILE* f = fopen("main.dat", "wb");

    if (f == nullptr) {
        printf("Ошибка открытия файла!\n");
        return;
    }

    int n;
    printf("Сколько государств добавить (не менее 5): ");
    scanf("%d", &n);

    while (n < 5) {
        printf("Введите количество не менее 5: ");
        scanf("%d", &n);
    }

    for (int i = 0; i < n; i++) {
        country c;

        printf("\nГосударство номер %d\n", i + 1);
        inputCountry(c);

        fwrite(&c, sizeof(country), 1, f);
    }

    fclose(f);
}

// Вывод содержимого файла
void printFile() {
    FILE* f = fopen("main.dat", "rb");

    if (f == nullptr) {
        printf("Ошибка открытия файла!\n");
        return;
    }

    country c;
    int i = 1;

    printf("\nИнформация о государствах:\n");

    while (fread(&c, sizeof(country), 1, f) == 1) {
        printf("\nГосударство номер %d", i++);
        printf("\nНазвание: %s", c.name);
        printf("\nГосударственный язык: %s", c.language);
        printf("\nДенежная единица: %s", c.currency);
        printf("\nКурс относительно доллара: %.4lf\n", c.rate);
    }

    fclose(f);
}

// Поиск государства по названию
int findCountry(const char name[]) {
    FILE* f = fopen("main.dat", "rb");

    if (f == nullptr) {
        return -1;
    }

    country c;
    int i = 0;
    int result = -1;

    while (fread(&c, sizeof(country), 1, f) == 1) {
        if (strcmp(c.name, name) == 0) {
            result = i;
            break;
        }
        i++;
    }

    fclose(f);
    return result;
}

// Удаление государства
void deleteCountry(int position) {
    FILE* f = fopen("main.dat", "rb");
    FILE* temp = fopen("temp.dat", "wb");

    if (f == nullptr || temp == nullptr) {
        printf("Ошибка открытия файла!\n");

        if (f != nullptr) fclose(f);
        if (temp != nullptr) fclose(temp);

        return;
    }

    country c;
    int i = 0;

    while (fread(&c, sizeof(country), 1, f) == 1) {
        if (i != position) {
            fwrite(&c, sizeof(country), 1, temp);
        }
        i++;
    }

    fclose(f);
    fclose(temp);

    remove("main.dat");
    rename("temp.dat", "main.dat");

    printf("Государство удалено!\n");
}

// Добавление двух государств в конец файла
void addCountries() {
    FILE* f = fopen("main.dat", "ab");

    if (f == nullptr) {
        printf("Ошибка открытия файла!\n");
        return;
    }

    for (int i = 0; i < 2; i++) {
        country c;

        printf("\nНовое государство номер %d\n", i + 1);
        inputCountry(c);

        fwrite(&c, sizeof(country), 1, f);
    }

    fclose(f);
}

int main() {
    setlocale(LC_ALL, ".65001");

    createFile();

    printf("\nИсходный файл:");
    printFile();

    char name[100];

    printf("\nВведите название государства для удаления: ");
    scanf(" %99[^\n]", name);

    int position = findCountry(name);

    if (position != -1) {
        deleteCountry(position);
    }
    else {
        printf("Государство не найдено!\n");
    }

    addCountries();

    printf("\nФайл после редактирования:");
    printFile();

    remove("main.dat");

    return 0;
}