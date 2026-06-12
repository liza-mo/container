#include "stack.h"


Node::Node(int d, Node* n) : data(d), next(n) {} //конструктор по умолчанию 
int Node::getData() const { return data; } //геттер
Node* Node::getNext() const { return next; } //геттер 
void Node::setNext(Node* n) { next = n; } //сеттер


Stack::Stack() : head(nullptr) {} //конструктор стека 
Stack::~Stack() { clear(); } //деструктор 

void Stack::push(int value) {       //добавление элем на вершину стека
    head = new Node(value, head);
}

void Stack::pop() {             //удаление верхнеого элем
    if (empty()) throw StackException("pop from empty stack");
    Node* t = head;
    head = head->getNext();
    delete t;
}

int Stack::top() {              //получение значение верхнего элем
    if (empty()) throw StackException("top from empty stack");
    return head->getData();
}

bool Stack::empty() const {        //проверка пуст ли стек
    return head == nullptr;
}

void Stack::clear() {           //очистка стека 
    while (!empty()) pop();
}