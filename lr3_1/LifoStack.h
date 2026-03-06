#ifndef LIFO_STACK_H
#define LIFO_STACK_H

#include <string>
#include <iostream>
#include <fstream>

class LifoStack {
private:
    struct Node {
        std::string data;
        Node* next;

        Node(std::string val, Node* next_node = nullptr) 
            : data(std::move(val)), next(next_node) {}
    };

    Node* top_element;

    // Вспомогательный метод очистки
    void clearInternal();

public:
    // Конструктор
    LifoStack();

    // Деструктор
    ~LifoStack();

    // Запрет копирования
    LifoStack(const LifoStack&) = delete;
    LifoStack& operator=(const LifoStack&) = delete;

    // Основные операции
    void push(const std::string& value);
    std::string pop();
    [[nodiscard]] std::string peek() const;

    // Информационные методы
    [[nodiscard]] bool isEmpty() const;
    void display() const;
    void clear();

    // Файловые операции
    void readFile(const std::string& filename);
    void writeFile(const std::string& filename) const;
};

#endif // LIFO_STACK_H
