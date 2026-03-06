#include "LifoStack.h"

// --- Конструктор и Деструктор ---

LifoStack::LifoStack() : top_element(nullptr) {}

LifoStack::~LifoStack() {
    clearInternal();
}

void LifoStack::clearInternal() {
    while (!isEmpty()) {
        pop();
    }
}

void LifoStack::clear() {
    clearInternal();
}

// --- Основные операции ---

void LifoStack::push(const std::string& value) {
    top_element = new Node(value, top_element);
}

std::string LifoStack::pop() {
    if (top_element == nullptr) {
        std::cerr << "ОШИБКА: Стек пуст!" << std::endl;
        return "";
    }

    Node* temp = top_element;
    std::string value = temp->data;
    top_element = top_element->next;
    
    delete temp;
    return value;
}

std::string LifoStack::peek() const {
    if (top_element == nullptr) {
        std::cerr << "ОШИБКА: Стек пуст!" << std::endl;
        return "";
    }
    return top_element->data;
}

bool LifoStack::isEmpty() const {
    return top_element == nullptr;
}

void LifoStack::display() const {
    std::cout << "Стек LIFO (сверху вниз): ";
    Node* current = top_element;
    while (current != nullptr) {
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}

// --- Файловые операции ---

void LifoStack::readFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "ОШИБКА: Не могу открыть файл " << filename << std::endl;
        return;
    }

    clear(); // Очищаем текущий стек

    std::string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            push(line);
        }
    }
    file.close();
}

void LifoStack::writeFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "ОШИБКА: Не могу создать файл " << filename << std::endl;
        return;
    }

    // Для записи в "правильном" порядке (от дна к вершине или наоборот,
    // в зависимости от требований, обычно стек сохраняют так, чтобы при чтении
    // восстановить порядок).
    // Оригинальный код использует временный стек для инверсии.
    
    LifoStack tempStack;
    Node* current = top_element;
    
    // Копируем во временный стек (это перевернет порядок)
    while (current != nullptr) {
        tempStack.push(current->data);
        current = current->next;
    }

    // Извлекаем из временного стека и пишем в файл
    while (!tempStack.isEmpty()) {
        file << tempStack.pop() << std::endl;
    }

    file.close();
    // tempStack уничтожится автоматически деструктором
}
