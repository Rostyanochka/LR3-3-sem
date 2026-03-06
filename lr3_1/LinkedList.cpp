#include "LinkedList.h"

// Конструктор
LinkedList::LinkedList() : first_node(nullptr) {}

// Деструктор
LinkedList::~LinkedList() {
    clearInternal();
}

// Приватная очистка
void LinkedList::clearInternal() {
    while (first_node != nullptr) {
        removeFront();
    }
}

// Публичная очистка
void LinkedList::clear() {
    clearInternal();
}

// Добавление в начало
void LinkedList::addFront(const std::string& value) {
    first_node = new Node(value, first_node);
}

// Добавление в конец
void LinkedList::addBack(const std::string& value) {
    auto* new_node = new Node(value, nullptr);
    if (first_node == nullptr) {
        first_node = new_node;
        return;
    }
    
    Node* current = first_node;
    while (current->next_ptr != nullptr) {
        current = current->next_ptr;
    }
    current->next_ptr = new_node;
}

// Вставка ПОСЛЕ
bool LinkedList::insertAfter(const std::string& target_value, const std::string& new_value) {
    Node* current = first_node;
    while (current != nullptr && current->info != target_value) {
        current = current->next_ptr;
    }

    if (current != nullptr) {
        current->next_ptr = new Node(new_value, current->next_ptr);
        return true;
    }
    return false;
}

// Вставка ПЕРЕД
bool LinkedList::insertBefore(const std::string& target_value, const std::string& new_value) {
    if (first_node == nullptr) return false;

    if (first_node->info == target_value) {
        addFront(new_value);
        return true;
    }

    Node* current = first_node;
    while (current->next_ptr != nullptr && current->next_ptr->info != target_value) {
        current = current->next_ptr;
    }

    if (current->next_ptr != nullptr) {
        // Мы нашли узел, чей next имеет target_value. Вставляем между current и current->next
        current->next_ptr = new Node(new_value, current->next_ptr);
        return true;
    }
    return false;
}

// Удаление первого
void LinkedList::removeFront() {
    if (first_node == nullptr) return;
    Node* temp = first_node;
    first_node = first_node->next_ptr;
    delete temp;
}

// Удаление последнего
void LinkedList::removeBack() {
    if (first_node == nullptr) return;
    
    if (first_node->next_ptr == nullptr) {
        delete first_node;
        first_node = nullptr;
        return;
    }

    Node* current = first_node;
    while (current->next_ptr->next_ptr != nullptr) {
        current = current->next_ptr;
    }
    delete current->next_ptr;
    current->next_ptr = nullptr;
}

// Удаление ПОСЛЕ
bool LinkedList::removeAfter(const std::string& target_value) {
    Node* current = first_node;
    while (current != nullptr && current->info != target_value) {
        current = current->next_ptr;
    }

    if (current != nullptr && current->next_ptr != nullptr) {
        Node* temp = current->next_ptr;
        current->next_ptr = current->next_ptr->next_ptr;
        delete temp;
        return true;
    }
    return false;
}

// Удаление ПЕРЕД
bool LinkedList::removeBefore(const std::string& target_value) {
    if (first_node == nullptr) return false;
    if (first_node->info == target_value) return false;

    if (first_node->next_ptr != nullptr && first_node->next_ptr->info == target_value) {
        removeFront();
        return true;
    }

    Node* current = first_node;
    // Ищем узел, у которого через одного соседа стоит target_value (current -> to_delete -> target)
    while (current->next_ptr != nullptr && 
           current->next_ptr->next_ptr != nullptr && 
           current->next_ptr->next_ptr->info != target_value) {
        current = current->next_ptr;
    }

    if (current->next_ptr != nullptr && 
        current->next_ptr->next_ptr != nullptr && 
        current->next_ptr->next_ptr->info == target_value) {
        
        Node* temp = current->next_ptr;
        current->next_ptr = temp->next_ptr;
        delete temp;
        return true;
    }
    return false;
}

// Удаление по значению
void LinkedList::removeValue(const std::string& value) {
    if (first_node == nullptr) return;

    if (first_node->info == value) {
        removeFront();
        return;
    }

    Node* current = first_node;
    while (current->next_ptr != nullptr && current->next_ptr->info != value) {
        current = current->next_ptr;
    }

    if (current->next_ptr != nullptr) {
        Node* temp = current->next_ptr;
        current->next_ptr = temp->next_ptr;
        delete temp;
    }
}

// Поиск (возвращает bool вместо указателя)
bool LinkedList::contains(const std::string& value) const {
    Node* current = first_node;
    while (current != nullptr) {
        if (current->info == value) {
            return true;
        }
        current = current->next_ptr;
    }
    return false;
}

// Вывод на экран
void LinkedList::show() const {
    std::cout << "Односвязный список: ";
    Node* current = first_node;
    while (current != nullptr) {
        std::cout << current->info << " -> ";
        current = current->next_ptr;
    }
    std::cout << "NULL" << std::endl;
}

bool LinkedList::isEmpty() const {
    return first_node == nullptr;
}

// Чтение из файла
void LinkedList::readFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "ОШИБКА: Не могу открыть файл " << filename << std::endl;
        return;
    }
    
    clear();
    std::string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            addBack(line);
        }
    }
    file.close();
}

// Запись в файл
void LinkedList::writeFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "ОШИБКА: Не могу создать файл " << filename << std::endl;
        return;
    }
    
    Node* current = first_node;
    while (current != nullptr) {
        file << current->info << std::endl;
        current = current->next_ptr;
    }
    file.close();
}
