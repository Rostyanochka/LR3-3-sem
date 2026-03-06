#include "FifoQueue.h"

// --- Конструктор и Деструктор ---

FifoQueue::FifoQueue() : front_ptr(nullptr), rear_ptr(nullptr) {}

FifoQueue::~FifoQueue() {
    clearInternal();
}

void FifoQueue::clearInternal() {
    while (!isEmpty()) {
        dequeue();
    }
}

void FifoQueue::clear() {
    clearInternal();
}

// --- Основные операции ---

void FifoQueue::enqueue(const std::string& value) {
    auto* new_node = new Node(value, nullptr);

    if (rear_ptr == nullptr) { 
        // Если очередь пуста, новый элемент становится и началом, и концом
        front_ptr = new_node;
        rear_ptr = new_node;
    } else {
        // Добавляем в конец
        rear_ptr->next = new_node;
        rear_ptr = new_node;
    }
}

std::string FifoQueue::dequeue() {
    if (front_ptr == nullptr) {
        std::cerr << "ОШИБКА: Очередь пуста!" << std::endl;
        return "";
    }

    Node* temp = front_ptr;
    std::string value = temp->data;
    
    front_ptr = front_ptr->next;

    // Если удалили единственный элемент, очередь стала пустой -> rear тоже nullptr
    if (front_ptr == nullptr) {
        rear_ptr = nullptr;
    }

    delete temp;
    return value;
}

std::string FifoQueue::front() const {
    if (front_ptr == nullptr) {
        std::cerr << "ОШИБКА: Очередь пуста!" << std::endl;
        return "";
    }
    return front_ptr->data;
}

// --- Информационные методы ---

bool FifoQueue::isEmpty() const {
    return front_ptr == nullptr;
}

void FifoQueue::display() const {
    std::cout << "Очередь FIFO (спереди назад): ";
    Node* current = front_ptr;
    while (current != nullptr) {
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}

// --- Работа с файлами ---

void FifoQueue::readFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "ОШИБКА: Не могу открыть файл " << filename << std::endl;
        return;
    }

    clear();
    std::string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            enqueue(line);
        }
    }
    file.close();
}

void FifoQueue::writeFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "ОШИБКА: Не могу создать файл " << filename << std::endl;
        return;
    }

    Node* current = front_ptr;
    while (current != nullptr) {
        file << current->data << std::endl;
        current = current->next;
    }
    file.close();
}
