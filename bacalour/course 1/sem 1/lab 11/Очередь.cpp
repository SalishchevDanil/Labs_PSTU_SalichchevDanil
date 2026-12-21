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
    Node* head;
    Node* tail;
    int size;

    Queue() {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    // Добавление элемента в конец очереди (enqueue)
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

    // Добавление элемента в начало (не стандартная операция очереди)
    void pushFront(const char* value) {
        Node* temp = new Node(value);
        temp->next = head;
        head = temp;
        if (tail == nullptr) tail = temp;
        ++size;
    }

    // Удаление элемента из начала очереди (dequeue)
    void pop() {
        if (head == nullptr) return;
        Node* temp = head;
        head = head->next;
        delete temp;
        --size;
        if (head == nullptr) tail = nullptr;
    }

    // Удаление первого найденного элемента с заданным значением через временную очередь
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

    // Добавление K элементов в начало через временную очередь
    void addKFront(int k) {
        if (k < 0) {
            cout << "Количество не может быть отрицательным." << endl;
            return;
        }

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
        if (tail == nullptr) tail = temp.tail;
        size += temp.size;

        temp.head = nullptr;
        temp.tail = nullptr;
        temp.size = 0;
    }

    // Добавление K элементов в конец очереди
    void addKBack(int k) {
        if (k < 0) {
            cout << "Количество не может быть отрицательным." << endl;
            return;
        }

        for (int i = 0; i < k; ++i) {
            string value;
            cout << "Элемент " << i + 1 << ": ";
            getline(cin >> ws, value);
            push(value.c_str());
        }
    }

    // В очереди вставка перед началом доступна только перед текущим первым элементом.
    void insertBefore(const char* key, const char* value) {
        if (head == nullptr || strcmp(head->data, key) != 0) {
            cout << "Очередь не поддерживает вставку перед произвольным внутренним элементом." << endl;
            return;
        }
        pushFront(value);
    }

    // В очереди вставка после конца доступна только после текущего последнего элемента.
    void insertAfter(const char* key, const char* value) {
        if (tail == nullptr || strcmp(tail->data, key) != 0) {
            cout << "Очередь не поддерживает вставку после произвольного внутреннего элемента." << endl;
            return;
        }
        push(value);
    }

    // Удаление K элементов возможно только с индекса 0 (из начала очереди).
    void deleteKFromIndex(int index, int k) {
        if (index != 0 || k < 0 || k > size) {
            cout << "Для очереди удаление возможно только с индекса 0 и в пределах ее размера." << endl;
            return;
        }

        for (int i = 0; i < k; ++i)
            pop();

        cout << "Удаление выполнено." << endl;
    }

    // Добавление K элементов возможно в начало или конец; вставка в середину не является операцией очереди.
    void addKAtIndex(int index, int k) {
        if (index == 0) addKFront(k);
        else if (index == size) addKBack(k);
        else cout << "Очередь не поддерживает вставку в середину без нарушения принципа FIFO." << endl;
    }

    // Сортировка не входит в базовые операции очереди: для нее пришлось бы копировать элементы
    // во вспомогательный массив/структуру и фактически перестраивать очередь.
    void insertionSort() {
        cout << "Сортировка вставками не реализуется как базовая операция очереди FIFO." << endl;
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
        if (!file.is_open()) {
            cout << "Ошибка открытия файла." << endl;
            return;
        }
        for (Node* temp = head; temp != nullptr; temp = temp->next)
            file << temp->data << endl;
        file.close();
        cout << "Очередь сохранена в файл." << endl;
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
    int n, k, index;
    string value, key;

    cout << "Количество элементов: ";
    cin >> n;
    if (n < 0) return 0;

    for (int i = 0; i < n; ++i) {
        cout << "Введите строку: ";
        getline(cin >> ws, value);
        q.push(value.c_str());
    }

    cout << "\nИсходная очередь: ";
    q.show();

    cout << "\nЗначение для удаления: ";
    getline(cin >> ws, key);
    q.deleteKey(key.c_str());

    cout << "\nСколько элементов добавить в начало? ";
    cin >> k;
    q.addKFront(k);

    cout << "\nСколько элементов добавить в конец? ";
    cin >> k;
    q.addKBack(k);

    cout << "\nПеред каким значением вставить элемент (значение должно быть первым)? ";
    getline(cin >> ws, key);
    cout << "Новый элемент: ";
    getline(cin >> ws, value);
    q.insertBefore(key.c_str(), value.c_str());

    cout << "\nПосле какого значения вставить элемент (значение должно быть последним)? ";
    getline(cin >> ws, key);
    cout << "Новый элемент: ";
    getline(cin >> ws, value);
    q.insertAfter(key.c_str(), value.c_str());

    cout << "\nС какого индекса удалить элементы (для очереди нужен индекс 0)? ";
    cin >> index;
    cout << "Сколько элементов удалить? ";
    cin >> k;
    q.deleteKFromIndex(index, k);

    cout << "\nС какого индекса добавить элементы (0 — начало, размер — конец)? ";
    cin >> index;
    cout << "Сколько элементов добавить? ";
    cin >> k;
    q.addKAtIndex(index, k);

    cout << "\nСортировка:" << endl;
    q.insertionSort();

    cout << "Итоговая очередь: ";
    q.show();
    q.save();

    q.clear();
    cout << "После очистки: ";
    q.show();
    q.load();
    cout << "После восстановления: ";
    q.show();

    q.clear();
    return 0;
}
