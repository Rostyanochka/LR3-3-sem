#include "DynamicArray.h"

// Конструктор
DynamicArray::DynamicArray(int start_size) {
    if (start_size <= 0) {
        start_size = 10;
    }
    elements = new std::string[start_size];
    count = 0;
    max_size = start_size;
}

// Деструктор
DynamicArray::~DynamicArray() {
    delete[] elements;
}

// Приватный метод resize (ранее da_resize)
void DynamicArray::resize(int new_size) {
    auto* new_elements = new std::string[new_size]; 
    for (int i = 0; i < count; i++) {
        new_elements[i] = elements[i];
    }
    delete[] elements;
    elements = new_elements;
    max_size = new_size;
}

// Добавление в конец (ранее da_push)
void DynamicArray::push(const std::string& value) {
    if (count >= max_size) {
        resize(max_size * 2);
    }
    elements[count++] = value;
}

// Вставка по индексу (ранее da_insert_at)
void DynamicArray::insertAt(int position, const std::string& value) {
    if (position < 0 || position > count) {
        std::cerr << "ОШИБКА: Позиция вне границ массива!" << std::endl;
        return; 
    }
    if (count >= max_size) {
        resize(max_size * 2);
    }
    // Сдвигаем элементы вправо
    for (int i = count; i > position; i--) {
        elements[i] = elements[i - 1];
    }
    elements[position] = value;
    count++;
}

// Получение элемента (ранее da_get)
std::string DynamicArray::get(int position) const {
    if (position < 0 || position >= count) {
        std::cerr << "ОШИБКА: Позиция вне границ массива!" << std::endl;
        return ""; // Возвращаем пустую строку при ошибке
    }
    return elements[position];
}

// Удаление элемента (ранее da_remove_at)
void DynamicArray::removeAt(int position) {
    if (position < 0 || position >= count) {
        std::cerr << "ОШИБКА: Позиция вне границ массива!" << std::endl;
        return;
    }
    // Сдвигаем элементы влево
    for (int i = position; i < count - 1; i++) {
        elements[i] = elements[i + 1];
    }
    count--;
}

// Установка значения (ранее da_set)
void DynamicArray::set(int position, const std::string& value) {
    if (position < 0 || position >= count) {
        std::cerr << "ОШИБКА: Позиция вне границ массива!" << std::endl;
        return;
    }
    elements[position] = value;
}

// Получение размера (ранее da_size)
int DynamicArray::size() const {
    return count;
}

bool DynamicArray::isEmpty() const {
    return count == 0;
}

// Очистка массива (полезно для readFile)
void DynamicArray::clear() {
    delete[] elements;
    count = 0;
    max_size = 10; // Сбрасываем к дефолтному размеру
    elements = new std::string[max_size];
}

// Вывод (ранее da_display)
void DynamicArray::display() const {
    std::cout << "Динамический массив [" << count << "]: ";
    for (int i = 0; i < count; i++) {
        std::cout << elements[i] << " ";
    }
    std::cout << std::endl;
}

// Чтение из файла (ранее da_read_file)
void DynamicArray::readFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "ОШИБКА: Не могу открыть файл " << filename << std::endl;
        return;
    }
    
    clear(); // Очищаем текущий массив перед чтением нового
    
    std::string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            push(line);
        }
    }
    file.close();
}

// Запись в файл (ранее da_write_file)
void DynamicArray::writeFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "ОШИБКА: Не могу создать файл " << filename << std::endl;
        return;
    }
    for (int i = 0; i < count; i++) {
        file << elements[i] << std::endl;
    }
    file.close();
}
