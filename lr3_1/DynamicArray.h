#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <string>
#include <iostream>
#include <fstream>
#include <stdexcept> // Для исключений

class DynamicArray {
private:
    std::string* elements; // Указатель на массив (private)
    int count;             // Текущее количество элементов
    int max_size;          // Текущая вместимость

    // Вспомогательный метод для изменения размера (скрыт от пользователя)
    void resize(int new_size);

public:
    // Конструктор (заменяет da_create)
    // explicit предотвращает неявные преобразования типов
    explicit DynamicArray(int start_size = 10);

    // Деструктор (заменяет da_clear для очистки памяти)
    ~DynamicArray();

    // Запрещаем копирование и присваивание для простоты (Rule of Three),
    // чтобы избежать двойного освобождения памяти.
    // В реальном проекте нужно реализовать конструктор копирования и оператор=.
    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    // Методы доступа и модификации
    void push(const std::string& value);
    void insertAt(int position, const std::string& value);
    std::string get(int position) const;
    void removeAt(int position);
    void set(int position, const std::string& value);
    
    // Информационные методы
    // [[nodiscard]] подсказывает линтеру, что возвращаемое значение не стоит игнорировать
    [[nodiscard]] int size() const;
    [[nodiscard]] bool isEmpty() const;
    void display() const;

    // Работа с файлами
    void readFile(const std::string& filename);
    void writeFile(const std::string& filename) const;
    
    // Метод очистки (если нужно переиспользовать объект)
    void clear();
};

#endif // DYNAMIC_ARRAY_H
