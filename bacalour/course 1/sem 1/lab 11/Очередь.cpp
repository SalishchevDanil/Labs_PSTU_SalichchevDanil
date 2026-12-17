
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

struct Queue {
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;

    void push(const char* value) {
        Node* temp = new Node(value);

        if (head == nullptr)
            head = tail = temp;
        else {
            tail->next = temp;
            tail = temp;
        }

        ++size;
    }

    void pop() {
        if (head == nullptr) return;

        Node* temp = head;
        head = head->next;

        if (head == nullptr)
            tail = nullptr;

        delete temp;
        --size;
    }

    void deleteKey(const char* key) {
        Queue temp;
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

    void addKFront(int k) {
        Queue temp;

        for (int i = 0; i < k; ++i) {
            string value;
            cout << "Элемент " << i + 1 << ": ";
            getline(cin >> ws, value);
            temp.push(value.c_str());
        }

        if (temp.head == nullptr) return;

        temp.tail->next = head;
        head = temp.head;

        if (tail == nullptr)
            tail = temp.tail;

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
            push(value.c_str());
        }
    }

    void show() {
        Node* temp = head;
        cout << "Начало -> ";

        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }

        cout << "Конец" << endl;
    }

    void save() {
        ofstream file("list.txt");
        for (Node* temp = head; temp != nullptr; temp = temp->next)
            file << temp->data << endl;
        file.close();
    }

    void clear() {
        while (head != nullptr)
            pop();
    }

    void load() {
        ifstream file("list.txt");
        string value;

        while (getline(file, value))
            push(value.c_str());

        file.close();
    }

    ~Queue() {
        clear();
    }
};

int main() {
    setlocale(LC_ALL, ".65001");

    Queue q;
    int n, k;
    string value, key;

    cout << "Количество элементов: ";
    cin >> n;

    for (int i = 0; i < n; ++i) {
        cout << "Введите строку: ";
        getline(cin >> ws, value);
        q.push(value.c_str());
    }

    cout << "\nИсходная очередь: ";
    q.show();

    cout << "\nКлюч для удаления: ";
    getline(cin >> ws, key);
    q.deleteKey(key.c_str());

    cout << "\nСколько элементов добавить в начало? ";
    cin >> k;
    q.addKFront(k);

    cout << "\nСколько элементов добавить в конец? ";
    cin >> k;
    q.addKBack(k);

    cout << "\nИтоговая очередь: ";
    q.show();

    q.save();
    cout << "\nОчередь сохранена в файл." << endl;

    q.clear();
    cout << "После очистки: ";
    q.show();

    q.load();
    cout << "После восстановления: ";
    q.show();

    q.clear();
    return 0;
}
