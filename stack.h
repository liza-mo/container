#pragma once

#include <exception>
#include <string>

//класс исключения ошибок 
class StackException : public std::exception {
private:
    std::string msg;
public:
    explicit StackException(const std::string& m = "") : msg(m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

// узел односвязного списка
class Node {
private:
    int data;
    Node* next;
public:
    Node(int d, Node* n = nullptr); //конструктор
    int getData() const;        //геттер
    Node* getNext() const;      //геттер
    void setNext(Node* n);      //сеттер
};

// стек на основе односвязного списка
class Stack {
private:
    Node* head;         //указатель на вершину 
public:
    Stack();    //конструкор 
    ~Stack();   //деструктор
    Stack(const Stack&) = delete;   //запрещаем  копирование
    Stack& operator=(const Stack&) = delete;

    void push(int value);
    void pop();
    int top();
    bool empty() const;
    void clear();
};