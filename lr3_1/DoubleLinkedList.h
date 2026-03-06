#ifndef DOUBLE_LINKED_LIST_H
#define DOUBLE_LINKED_LIST_H

#include <string>
#include <iostream>
#include <fstream>

class DoubleLinkedList {
private:
    // Структура узла скрыта (инкапсуляция)
    struct Node {
        std::string info;
        Node* prev_ptr;
        Node* next_ptr;

        Node(std::string val, Node* prev = nullptr, Node* next = nullptr)
            : info(std::move(val)), prev_ptr(prev), next_ptr(next) {}
    };

    Node* first_node;
    Node* last_node;

    // Внутренний метод очистки (используется в деструкторе)
    void clearInternal();

public:
    // Конструктор
    DoubleLinkedList();

    // Деструктор (RAII)
    ~DoubleLinkedList();

    // Запрет копирования
    DoubleLinkedList(const DoubleLinkedList&) = delete;
    DoubleLinkedList& operator=(const DoubleLinkedList&) = delete;

    // Основные операции
    void addFront(const std::string& value);
    void addBack(const std::string& value);

    bool insertAfter(const std::string& target_value, const std::string& new_value);
    bool insertBefore(const std::string& target_value, const std::string& new_value);

    bool removeAfter(const std::string& target_value);
    bool removeBefore(const std::string& target_value);
    
    void removeFront();
    void removeBack();
    void removeValue(const std::string& value); // Удаляет все вхождения

    // Поиск
    [[nodiscard]] bool contains(const std::string& value) const;

    // Информационные методы
    void showForward() const;
    void showBackward() const;
    void clear();
    [[nodiscard]] bool isEmpty() const;

    // Файловые операции
    void readFile(const std::string& filename);
    void writeFile(const std::string& filename) const;
};

#endif // DOUBLE_LINKED_LIST_H
