
#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

// Создание исходного файла
void inlinedata() {
    FILE* f = fopen("f1.txt", "w");

    if (f == nullptr) {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    int n;
    cout << "Сколько строк в файле? ";
    (cin >> n).ignore();

    while (n < 10) {
        cout << "Введите не менее 10 строк: ";
        (cin >> n).ignore();
    }

    char str[256];

    for (int i = 0; i < n; ++i) {
        cout << "Строка " << i + 1 << ": ";
        cin.getline(str, sizeof(str));

        fputs(str, f);
        fputc('\n', f);
    }

    fclose(f);
}

// Проверка строки на наличие одинаковых слов
bool sameWords(const char* s) {
    char buf[256];
    strcpy(buf, s);

    const char* delims = " \t\n\r.,!?;:-()\"";

    char* words[128];
    int count = 0;

    for (char* p = strtok(buf, delims);
         p != nullptr && count < 128;
         p = strtok(nullptr, delims)) {

        words[count++] = p;
    }

    for (int i = 0; i < count; ++i) {
        for (int j = i + 1; j < count; ++j) {
            if (strcmp(words[i], words[j]) == 0) {
                return true;
            }
        }
    }

    return false;
}

// Копирование подходящих строк из F1 в F2
void copy() {
    FILE* f1 = fopen("f1.txt", "r");
    FILE* f2 = fopen("f2.txt", "w");

    if (f1 == nullptr || f2 == nullptr) {
        cout << "Ошибка открытия файла!\n";

        if (f1 != nullptr) fclose(f1);
        if (f2 != nullptr) fclose(f2);

        return;
    }

    char m[256];

    while (fgets(m, sizeof(m), f1) != nullptr) {
        m[strcspn(m, "\n")] = '\0';

        if (sameWords(m)) {
            fputs(m, f2);
            fputc('\n', f2);
        }
    }

    fclose(f1);
    fclose(f2);
}

// Вывод содержимого файла
void read(const char* name) {
    FILE* f = fopen(name, "r");

    if (f == nullptr) {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    char m[256];

    while (fgets(m, sizeof(m), f) != nullptr) {
        fputs(m, stdout);
    }

    fclose(f);
}

// Подсчёт гласных в последней строке F2
void countVowels() {
    FILE* f = fopen("f2.txt", "r");

    if (f == nullptr) {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    char buf[256];
    char last[256] = "";
    bool found = false;

    while (fgets(buf, sizeof(buf), f) != nullptr) {
        strcpy(last, buf);
        found = true;
    }

    fclose(f);

    if (!found) {
        cout << "В файле F2 нет строк!\n";
        return;
    }

    // Убираем символы переноса строки
    last[strcspn(last, "\n")] = '\0';

    const char* vowels[] = {
        "а", "е", "ё", "и", "о",
        "у", "ы", "э", "ю", "я",
        "А", "Е", "Ё", "И", "О",
        "У", "Ы", "Э", "Ю", "Я"
    };

    int count = 0;

    for (int i = 0; last[i] != '\0';) {
        bool isVowel = false;

        for (int j = 0; j < 20; ++j) {
            if (strncmp(&last[i], vowels[j], 2) == 0) {
                count++;
                i += 2;
                isVowel = true;
                break;
            }
        }

        if (!isVowel) {
            i++;
        }
    }

    cout << "\nКоличество гласных в последней строке F2: "
         << count << endl;
}

int main() {
    setlocale(LC_ALL, ".65001");

    inlinedata();

    copy();

    cout << "\nСодержимое файла F2:\n";
    read("f2.txt");

    countVowels();

    return 0;
}
