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
    int size;

    List() {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    void pushfront(const char* value) {
        Node* temp = new Node(value);
        temp->next = head;

        if (head != nullptr)
            head->prev = temp;
        else
            tail = temp;

        head = temp;
        ++size;
    }

    void pushback(const char* value) {
        Node* temp = new Node(value);
        temp->prev = tail;

        if (tail != nullptr)
            tail->next = temp;
        else
            head = temp;

        tail = temp;
        ++size;
    }

    Node* getNodeAt(int index) {
        if (index < 0 || index >= size) return nullptr;

        Node* temp = head;
        for (int i = 0; i < index; ++i)
            temp = temp->next;

        return temp;
    }

    // Добавление K элементов в начало списка
    void addKFront(int k) {
        if (k < 0) {
            cout << "Количество не может быть отрицательным." << endl;
            return;
        }

        List temp;
        for (int i = 0; i < k; ++i) {
            string value;
            cout << "Элемент " << i + 1 << ": ";
            getline(cin >> ws, value);
            temp.pushback(value.c_str());
        }

        if (temp.head == nullptr) return;

        temp.tail->next = head;
        if (head != nullptr)
            head->prev = temp.tail;
        else
            tail = temp.tail;

        head = temp.head;
        size += temp.size;

        temp.head = nullptr;
        temp.tail = nullptr;
        temp.size = 0;
    }

    // Добавление K элементов в конец списка
    void addKBack(int k) {
        if (k < 0) {
            cout << "Количество не может быть отрицательным." << endl;
            return;
        }

        for (int i = 0; i < k; ++i) {
            string value;
            cout << "Элемент " << i + 1 << ": ";
            getline(cin >> ws, value);
            pushback(value.c_str());
        }
    }

    // Удаление первого элемента с заданным значением
    void deleteKey(const char* key) {
        Node* temp = head;

        while (temp != nullptr) {
            if (strcmp(temp->data, key) == 0) {
                if (temp->prev != nullptr)
                    temp->prev->next = temp->next;
                else
                    head = temp->next;

                if (temp->next != nullptr)
                    temp->next->prev = temp->prev;
                else
                    tail = temp->prev;

                delete temp;
                --size;
                cout << "Элемент удален." << endl;
                return;
            }
            temp = temp->next;
        }

        cout << "Элемент с таким значением не найден." << endl;
    }

    // Добавление элемента перед первым найденным значением
    void insertBefore(const char* key, const char* value) {
        Node* current = head;
        while (current != nullptr && strcmp(current->data, key) != 0)
            current = current->next;

        if (current == nullptr) {
            cout << "Заданное значение не найдено." << endl;
            return;
        }

        Node* temp = new Node(value);
        temp->next = current;
        temp->prev = current->prev;

        if (current->prev != nullptr)
            current->prev->next = temp;
        else
            head = temp;

        current->prev = temp;
        ++size;
    }

    // Добавление элемента после первого найденного значения
    void insertAfter(const char* key, const char* value) {
        Node* current = head;
        while (current != nullptr && strcmp(current->data, key) != 0)
            current = current->next;

        if (current == nullptr) {
            cout << "Заданное значение не найдено." << endl;
            return;
        }

        Node* temp = new Node(value);
        temp->prev = current;
        temp->next = current->next;

        if (current->next != nullptr)
            current->next->prev = temp;
        else
            tail = temp;

        current->next = temp;
        ++size;
    }

    // Удаление K элементов, начиная с индекса index (индексация с нуля)
    void deleteKFromIndex(int index, int k) {
        if (index < 0 || k < 0 || index > size || index + k > size) {
            cout << "Неверный индекс или количество элементов." << endl;
            return;
        }

        Node* current = getNodeAt(index);
        for (int i = 0; i < k; ++i) {
            Node* next = current->next;

            if (current->prev != nullptr)
                current->prev->next = current->next;
            else
                head = current->next;

            if (current->next != nullptr)
                current->next->prev = current->prev;
            else
                tail = current->prev;

            delete current;
            current = next;
            --size;
        }

        cout << "Удаление выполнено." << endl;
    }

    // Добавление K элементов перед элементом с индексом index
    void addKAtIndex(int index, int k) {
        if (index < 0 || index > size || k < 0) {
            cout << "Неверный индекс или количество элементов." << endl;
            return;
        }
        if (k == 0) return;

        List temp;
        for (int i = 0; i < k; ++i) {
            string value;
            cout << "Элемент " << i + 1 << ": ";
            getline(cin >> ws, value);
            temp.pushback(value.c_str());
        }

        if (index == 0) {
            temp.tail->next = head;
            if (head != nullptr)
                head->prev = temp.tail;
            else
                tail = temp.tail;
            head = temp.head;
        }
        else {
            Node* previous = getNodeAt(index - 1);
            Node* next = previous->next;

            previous->next = temp.head;
            temp.head->prev = previous;
            temp.tail->next = next;

            if (next != nullptr)
                next->prev = temp.tail;
            else
                tail = temp.tail;
        }

        size += temp.size;
        temp.head = nullptr;
        temp.tail = nullptr;
        temp.size = 0;
    }

    // Сортировка вставками по возрастанию (лексикографически)
    void insertionSort() {
        if (size < 2) {
            cout << "Для сортировки недостаточно элементов." << endl;
            return;
        }

        char** values = new char*[size];
        Node* current = head;
        for (int i = 0; i < size; ++i) {
            values[i] = current->data;
            current = current->next;
        }

        for (int i = 1; i < size; ++i) {
            char* key = values[i];
            int j = i - 1;

            while (j >= 0 && strcmp(values[j], key) > 0) {
                values[j + 1] = values[j];
                --j;
            }
            values[j + 1] = key;

            current = head;
            for (int j = 0; j < size; ++j) {
                current->data = values[j];
                current = current->next;
            }

            cout << "Проход " << i << ": ";
            show();
        }

        delete[] values;
    }

    void show() {
        Node* temp = head;
        cout << "Список: ";
        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    void saveToFile() {
        ofstream file("list.txt");
        if (!file.is_open()) {
            cout << "Ошибка открытия файла." << endl;
            return;
        }

        for (Node* temp = head; temp != nullptr; temp = temp->next)
            file << temp->data << endl;

        file.close();
        cout << "Список сохранен в файл." << endl;
    }

    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        size = 0;
    }

    void loadFromFile() {
        ifstream file("list.txt");
        if (!file.is_open()) {
            cout << "Ошибка открытия файла." << endl;
            return;
        }

        clear();
        string value;
        while (getline(file, value))
            pushback(value.c_str());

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
    int n, k, index;
    string value, key;

    cout << "Сколько элементов в списке? ";
    cin >> n;
    if (n < 0) return 0;

    cout << "Введите элементы списка:" << endl;
    for (int i = 0; i < n; ++i) {
        getline(cin >> ws, value);
        list.pushback(value.c_str());
    }

    list.show();

    cout << "\nЗначение для удаления: ";
    getline(cin >> ws, key);
    list.deleteKey(key.c_str());
    list.show();

    cout << "\nСколько элементов добавить в начало? ";
    cin >> k;
    list.addKFront(k);
    list.show();

    cout << "\nСколько элементов добавить в конец? ";
    cin >> k;
    list.addKBack(k);
    list.show();

    cout << "\nПеред каким значением вставить элемент? ";
    getline(cin >> ws, key);
    cout << "Новый элемент: ";
    getline(cin >> ws, value);
    list.insertBefore(key.c_str(), value.c_str());
    list.show();

    cout << "\nПосле какого значения вставить элемент? ";
    getline(cin >> ws, key);
    cout << "Новый элемент: ";
    getline(cin >> ws, value);
    list.insertAfter(key.c_str(), value.c_str());
    list.show();

    cout << "\nС какого индекса удалить элементы? ";
    cin >> index;
    cout << "Сколько элементов удалить? ";
    cin >> k;
    list.deleteKFromIndex(index, k);
    list.show();

    cout << "\nС какого индекса добавить элементы? ";
    cin >> index;
    cout << "Сколько элементов добавить? ";
    cin >> k;
    list.addKAtIndex(index, k);
    list.show();

    cout << "\nСортировка вставками:" << endl;
    list.insertionSort();

    list.saveToFile();
    cout << "\nОчистка списка:" << endl;
    list.clear();
    list.show();

    cout << "Восстановление списка:" << endl;
    list.loadFromFile();
    list.show();

    return 0;
}
