#ifndef FIFO_QUEUE_H
#define FIFO_QUEUE_H

#include <string>
#include <iostream>
#include <fstream>

class FifoQueue {
private:
    // Структура узла скрыта
    struct Node {
        std::string data;
        Node* next;

        Node(std::string val, Node* next_ptr = nullptr)
            : data(std::move(val)), next(next_ptr) {}
    };

    Node* front_ptr; // Указатель на начало (отсюда забираем)
    Node* rear_ptr;  // Указатель на конец (сюда добавляем)

    // Вспомогательный метод очистки
    void clearInternal();

public:
    // Конструктор
    FifoQueue();

    // Деструктор (RAII)
    ~FifoQueue();

    // Запрет копирования
    FifoQueue(const FifoQueue&) = delete;
    FifoQueue& operator=(const FifoQueue&) = delete;

    // Основные операции
    void enqueue(const std::string& value); // Добавление
    std::string dequeue();                  // Извлечение
    [[nodiscard]] std::string front() const; // Просмотр первого

    // Информационные методы
    [[nodiscard]] bool isEmpty() const;
    void display() const;
    void clear();

    // Работа с файлами
    void readFile(const std::string& filename);
    void writeFile(const std::string& filename) const;
};

#endif // FIFO_QUEUE_H
