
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

struct List {
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;

    void pushfront(const char* value) {
        Node* temp = new Node(value);
        temp->next = head;
        head = temp;
        if (tail == nullptr) tail = temp;
        ++size;
    }

    void pushback(const char* value) {
        Node* temp = new Node(value);
        if (head == nullptr) head = tail = temp;
        else {
            tail->next = temp;
            tail = temp;
        }
        ++size;
    }

    void deleteKey(const char* key) {
        Node* temp = head;
        Node* prev = nullptr;

        while (temp != nullptr) {
            if (strcmp(temp->data, key) == 0) {
                if (prev == nullptr) head = temp->next;
                else prev->next = temp->next;

                if (temp == tail) tail = prev;

                delete temp;
                --size;
                cout << "Элемент удален." << endl;
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Элемент не найден." << endl;
    }

    void addKFront(int k) {
        List temp;

        for (int i = 0; i < k; ++i) {
            string value;
            cout << "Элемент " << i + 1 << ": ";
            getline(cin >> ws, value);
            temp.pushback(value.c_str());
        }

        if (temp.head == nullptr) return;

        temp.tail->next = head;
        head = temp.head;

        if (tail == nullptr) tail = temp.tail;

        size += temp.size;
        temp.head = nullptr;
        temp.tail = nullptr;
        temp.size = 0;
    }

    void addKBack(int k) {
        for (int i = 0; i < k; ++i) {
            string value;
            cout << "Элемент " << i + 1 << ": ";
            getline(cin >> ws, value);
            pushback(value.c_str());
        }
    }

    void show() {
        Node* temp = head;
        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }

    void save() {
        ofstream file("list.txt");
        for (Node* temp = head; temp != nullptr; temp = temp->next)
            file << temp->data << endl;
        file.close();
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

    void load() {
        ifstream file("list.txt");
        string value;
        while (getline(file, value))
            pushback(value.c_str());
        file.close();
    }

    ~List() {
        clear();
    }
};

int main() {
    setlocale(LC_ALL, ".65001");

    List list;
    int n, k;
    string value, key;

    cout << "Количество элементов: ";
    cin >> n;

    for (int i = 0; i < n; ++i) {
        cout << "Введите строку: ";
        getline(cin >> ws, value);
        list.pushback(value.c_str());
    }

    cout << "\nИсходный список: ";
    list.show();

    cout << "\nКлюч для удаления: ";
    getline(cin >> ws, key);
    list.deleteKey(key.c_str());

    cout << "\nСколько элементов добавить в начало? ";
    cin >> k;
    list.addKFront(k);

    cout << "\nСколько элементов добавить в конец? ";
    cin >> k;
    list.addKBack(k);

    cout << "\nИтоговый список: ";
    list.show();

    list.save();
    cout << "\nСписок сохранен в файл." << endl;

    list.clear();
    cout << "После очистки: ";
    list.show();

    list.load();
    cout << "После восстановления: ";
    list.show();

    list.clear();
    return 0;
}
