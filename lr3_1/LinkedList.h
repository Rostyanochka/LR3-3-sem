#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <string>
#include <iostream>
#include <fstream>

// Используем forward declaration, чтобы не засорять глобальное пространство
struct SChainNode;

class LinkedList {
private:
    struct Node {
        std::string info;
        Node* next_ptr;
        
        Node(std::string val, Node* next = nullptr) 
            : info(std::move(val)), next_ptr(next) {}
    };

    Node* first_node;

    // Вспомогательный метод очистки, используется в деструкторе и clean()
    void clearInternal();

public:
    // Конструктор (заменяет sc_init)
    LinkedList();

    // Деструктор (заменяет sc_clean при уничтожении объекта)
    ~LinkedList();

    // Запрещаем копирование, чтобы избежать double free без глубокого копирования
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    // Методы добавления
    void addFront(const std::string& value);
    void addBack(const std::string& value);
    bool insertAfter(const std::string& target_value, const std::string& new_value);
    bool insertBefore(const std::string& target_value, const std::string& new_value);

    // Методы удаления
    void removeFront();
    void removeBack();
    bool removeAfter(const std::string& target_value);
    bool removeBefore(const std::string& target_value);
    void removeValue(const std::string& value);

    // Поиск
    bool contains(const std::string& value) const; // Вместо возврата "сырого" указателя Node*
    
    // Информационные
    void show() const;
    void clear();
    [[nodiscard]] bool isEmpty() const;

    // Работа с файлами
    void readFile(const std::string& filename);
    void writeFile(const std::string& filename) const;
};

#endif // LINKED_LIST_H
