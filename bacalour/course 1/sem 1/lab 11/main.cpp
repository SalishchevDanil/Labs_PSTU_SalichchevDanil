#include <iostream>
#include <string>
#include <cstring>
#include <fstream>
using namespace std;

struct Node {
    char* data;
    Node* next;
    Node* prev;

    Node(const char* value) {
        data = new char[strlen(value) + 1];
        strcpy(data, value);
        next = nullptr;
        prev = nullptr;
    }

    ~Node() {
        delete[] data;
    }
};

struct List {
    Node* head;
    Node* tail;
    int size = 0;

    List() {
        head = nullptr;
        tail = nullptr;
    }

    // Добавление элемента в начало
    void pushfront(const char* value) {
        Node* temp = new Node(value);

        if (head == nullptr) {
            head = temp;
            tail = temp;
        }
        else {
            temp->next = head;
            head->prev = temp;
            head = temp;
        }

        ++size;
    }

    // Добавление элемента в конец
    void pushback(const char* value) {
        Node* temp = new Node(value);

        if (tail == nullptr) {
            head = temp;
            tail = temp;
        }
        else {
            temp->prev = tail;
            tail->next = temp;
            tail = temp;
        }

        ++size;
    }

    // Добавление K элементов в начало
    void addKFront(int k) {
        List temp;

        for (int i = 0; i < k; ++i) {
            string value;
            cout << "Введите строку: ";
            getline(cin >> ws, value);
            temp.pushback(value.c_str());
        }

        if (temp.head == nullptr) return;

        if (head == nullptr) {
            head = temp.head;
            tail = temp.tail;
        }
        else {
            temp.tail->next = head;
            head->prev = temp.tail;
            head = temp.head;
        }

        size += temp.size;

        temp.head = nullptr;
        temp.tail = nullptr;
        temp.size = 0;
    }

    // Добавление K элементов в конец
    void addKBack(int k) {
        for (int i = 0; i < k; ++i) {
            string value;
            cout << "Введите строку: ";
            getline(cin >> ws, value);
            pushback(value.c_str());
        }
    }

    // Удаление элемента с заданным ключом
    void deleteKey(const char* key) {
        Node* temp = head;

        while (temp != nullptr) {
            if (strcmp(temp->data, key) == 0) {
                if (temp->prev == nullptr)
                    head = temp->next;
                else
                    temp->prev->next = temp->next;

                if (temp->next == nullptr)
                    tail = temp->prev;
                else
                    temp->next->prev = temp->prev;

                delete temp;
                --size;

                cout << "Элемент удален." << endl;
                return;
            }

            temp = temp->next;
        }

        cout << "Элемент с таким ключом не найден." << endl;
    }

    // Вывод списка
    void show() {
        Node* temp = head;

        cout << "Список: ";

        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }

        cout << endl;
    }

    // Сохранение списка в файл
    void saveToFile() {
        ofstream file("list.txt");

        if (!file.is_open()) {
            cout << "Ошибка открытия файла." << endl;
            return;
        }

        Node* temp = head;

        while (temp != nullptr) {
            file << temp->data << endl;
            temp = temp->next;
        }

        file.close();
        cout << "Список сохранен в файл." << endl;
    }

    // Удаление всех элементов
    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }

        tail = nullptr;
        size = 0;
    }

    // Восстановление списка из файла
    void loadFromFile() {
        ifstream file("list.txt");

        if (!file.is_open()) {
            cout << "Ошибка открытия файла." << endl;
            return;
        }

        clear();

        string value;

        while (getline(file, value)) {
            pushback(value.c_str());
        }

        file.close();
        cout << "Список восстановлен из файла." << endl;
    }

    ~List() {
        clear();
    }
};

int main() {
    setlocale(LC_ALL, ".65001");

    List list;
    int n, k;
    string value;

    cout << "Сколько элементов в списке? ";
    cin >> n;

    cout << "Введите элементы списка:" << endl;

    for (int i = 0; i < n; ++i) {
        getline(cin >> ws, value);
        list.pushback(value.c_str());
    }

    list.show();

    cout << endl << "Введите ключ для удаления: ";
    getline(cin >> ws, value);

    list.deleteKey(value.c_str());
    list.show();

    cout << endl << "Сколько элементов добавить в начало? ";
    cin >> k;
    list.addKFront(k);
    list.show();

    cout << endl << "Сколько элементов добавить в конец? ";
    cin >> k;
    list.addKBack(k);
    list.show();

    list.saveToFile();

    cout << endl << "Очистка списка:" << endl;
    list.clear();
    list.show();

    cout << endl << "Восстановление списка:" << endl;
    list.loadFromFile();
    list.show();

    list.clear();

    return 0;
}