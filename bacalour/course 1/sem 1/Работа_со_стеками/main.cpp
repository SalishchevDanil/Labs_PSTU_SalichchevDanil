#include <iostream>
#include <string>
using namespace std;

struct Node{
    char data;
    Node* next;
};

struct Stack{
    Node* head;
    int size;
    Stack(){
        head = nullptr;
        size = 0;
    }
    ~Stack(){
        while(head != nullptr) pop();
    }

    void pop(){
        if(head == nullptr) return;
        Node* temp = head;
        head = head->next;
        delete temp;
        --size;
    }

    void push(char t){
        Node* temp = new Node;
        temp->data = t;
        temp->next = head;
        head = temp;
        ++size;
    }
};

int main(){
    string s; getline(cin, s); Stack m;
    for(int i = 0; i < s.size(); ++i){
        if(s[i] != '[' && s[i] != ']' && \
        s[i] != '{' && s[i] != '}' && s[i] != '(' && s[i] != ')') s.erase(i);
        else if(s[i] == ' ') s.erase(i);
    }
    for(int i = 0; i < s.size(); ++i){
        if(s[i] == '(') m.push('(');
        else if(s[i] == '[') m.push('[');
        else if(s[i] == '{') m.push('{');

        else if(s[i] == ')' && i != 0 && s[i-1] == '(') m.pop();
        else if(s[i] == ']' && i != 0 && s[i-1] == '[') m.pop();
        else if(s[i] == '}' && i != 0 && s[i-1] == '{') m.pop();

    }

    if(m.size) cout << "False";
    else cout << "True";
    return 0;
}