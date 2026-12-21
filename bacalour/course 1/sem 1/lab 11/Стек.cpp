#include <iostream>
#include <string>
#include <cstring>
#include <fstream>
using namespace std;

struct Node {
    char* data;
    Node* next;

    Node(const char* value) {
        data = new char[strlen(value) + 1];
        strcpy(data, value);
        next = nullptr;
    }

    ~Node() {
        delete[] data;
    }
};

struct Stack {
    Node* head;
    int size;

    Stack() {
        head = nullptr;
        size = 0;
    }

    // Добавление элемента на вершину стека
    void push(const char* value) {
        Node* temp = new Node(value);
        temp->next = head;
        head = temp;
        ++size;
    }

    // Удаление элемента с вершины стека
    void pop() {
        if (head == nullptr) return;
        Node* temp = head;
        head = head->next;
        delete temp;
        --size;
    }

    // Удаление первого найденного элемента с заданным значением
    void deleteKey(const char* key) {
        Stack temp;
        bool found = false;

        while (head != nullptr) {
            if (!found && strcmp(head->data, key) == 0) {
                pop();
                found = true;
            }
            else {
                temp.push(head->data);
                pop();
            }
        }

        while (temp.head != nullptr) {
            push(temp.head->data);
            temp.pop();
        }

        if (found) cout << "Элемент удален." << endl;
        else cout << "Элемент не найден." << endl;
    }

    // Добавление K элементов на вершину стека
    void addKFront(int k) {
        if (k < 0) {
            cout << "Количество не может быть отрицательным." << endl;
            return;
        }

        string* values = new string[k];
        for (int i = 0; i < k; ++i) {
            cout << "Элемент " << i + 1 << ": ";
            getline(cin >> ws, values[i]);
        }

        for (int i = k - 1; i >= 0; --i)
            push(values[i].c_str());

        delete[] values;
    }

    // Добавление K элементов в основание стека через временный массив
    void addKBack(int k) {
        if (k < 0) {
            cout << "Количество не может быть отрицательным." << endl;
            return;
        }

        string* values = new string[k];
        for (int i = 0; i < k; ++i) {
            cout << "Элемент " << i + 1 << ": ";
            getline(cin >> ws, values[i]);
        }

        string* old = new string[size];
        int n = 0;

        while (head != nullptr) {
            old[n++] = head->data;
            pop();
        }

        for (int i = k - 1; i >= 0; --i)
            push(values[i].c_str());

        for (int i = n - 1; i >= 0; --i)
            push(old[i].c_str());

        delete[] old;
        delete[] values;
    }

    // Вставка перед/после доступна напрямую, только если значение находится на вершине.
    void insertBefore(const char* key, const char* value) {
        if (head == nullptr || strcmp(head->data, key) != 0) {
            cout << "Нельзя выполнить напрямую: значение должно находиться на вершине стека." << endl;
            return;
        }
        push(value);
    }

    void insertAfter(const char* key, const char* value) {
        if (head == nullptr || strcmp(head->data, key) != 0) {
            cout << "Нельзя выполнить напрямую: значение должно находиться на вершине стека." << endl;
            return;
        }

        string topValue = head->data;
        pop();
        push(value);
        push(topValue.c_str());
    }

    // Удаление K элементов: стек позволяет удалять только с индекса 0 (с вершины).
    void deleteKFromIndex(int index, int k) {
        if (index != 0 || k < 0 || k > size) {
            cout << "Для стека удаление возможно только с индекса 0 и в пределах его размера." << endl;
            return;
        }

        for (int i = 0; i < k; ++i)
            pop();

        cout << "Удаление выполнено." << endl;
    }

    // Вставка K элементов возможна на вершину (индекс 0) или в основание (индекс size).
    void addKAtIndex(int index, int k) {
        if (index == 0) addKFront(k);
        else if (index == size) addKBack(k);
        else cout << "Стек не поддерживает вставку в середину без нарушения принципа LIFO." << endl;
    }

    // Сортировка вставками. Порядок элементов временно помещается в массив указателей,
    // после каждого прохода обновляется сам стек и выводится его состояние.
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
        cout << "Вершина -> ";
        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }

    void save() {
        ofstream file("list.txt");
        if (!file.is_open()) {
            cout << "Ошибка открытия файла." << endl;
            return;
        }
        for (Node* temp = head; temp != nullptr; temp = temp->next)
            file << temp->data << endl;
        file.close();
        cout << "Стек сохранен в файл." << endl;
    }

    void clear() {
        while (head != nullptr)
            pop();
    }

    void load() {
        ifstream file("list.txt");
        if (!file.is_open()) {
            cout << "Ошибка открытия файла." << endl;
            return;
        }

        clear();
        Stack temp;
        string value;
        while (getline(file, value))
            temp.push(value.c_str());

        while (temp.head != nullptr) {
            push(temp.head->data);
            temp.pop();
        }

        file.close();
    }

    ~Stack() {
        clear();
    }
};

int main() {
    setlocale(LC_ALL, ".65001");

    Stack s;
    int n, k, index;
    string value, key;

    cout << "Количество элементов: ";
    cin >> n;
    if (n < 0) return 0;

    for (int i = 0; i < n; ++i) {
        cout << "Введите строку: ";
        getline(cin >> ws, value);
        s.push(value.c_str());
    }

    cout << "\nИсходный стек: ";
    s.show();

    cout << "\nЗначение для удаления: ";
    getline(cin >> ws, key);
    s.deleteKey(key.c_str());

    cout << "\nСколько элементов добавить на вершину? ";
    cin >> k;
    s.addKFront(k);

    cout << "\nСколько элементов добавить в основание? ";
    cin >> k;
    s.addKBack(k);

    cout << "\nПеред каким значением вставить элемент (оно должно быть на вершине)? ";
    getline(cin >> ws, key);
    cout << "Новый элемент: ";
    getline(cin >> ws, value);
    s.insertBefore(key.c_str(), value.c_str());

    cout << "\nПосле какого значения вставить элемент (оно должно быть на вершине)? ";
    getline(cin >> ws, key);
    cout << "Новый элемент: ";
    getline(cin >> ws, value);
    s.insertAfter(key.c_str(), value.c_str());

    cout << "\nС какого индекса удалить элементы (для стека нужен индекс 0)? ";
    cin >> index;
    cout << "Сколько элементов удалить? ";
    cin >> k;
    s.deleteKFromIndex(index, k);

    cout << "\nС какого индекса добавить элементы (0 — вершина, размер — основание)? ";
    cin >> index;
    cout << "Сколько элементов добавить? ";
    cin >> k;
    s.addKAtIndex(index, k);

    cout << "\nСортировка вставками:" << endl;
    s.insertionSort();

    s.save();
    s.clear();
    cout << "После очистки: ";
    s.show();
    s.load();
    cout << "После восстановления: ";
    s.show();

    s.clear();
    return 0;
}
