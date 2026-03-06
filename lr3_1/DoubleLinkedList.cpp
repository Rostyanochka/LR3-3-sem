#include "DoubleLinkedList.h"

// --- Конструктор и Деструктор ---

DoubleLinkedList::DoubleLinkedList() : first_node(nullptr), last_node(nullptr) {}

DoubleLinkedList::~DoubleLinkedList() {
    clearInternal();
}

void DoubleLinkedList::clearInternal() {
    while (first_node != nullptr) {
        removeFront();
    }
}

void DoubleLinkedList::clear() {
    clearInternal();
}

bool DoubleLinkedList::isEmpty() const {
    return first_node == nullptr;
}

// --- Методы добавления ---

void DoubleLinkedList::addFront(const std::string& value) {
    auto* new_node = new Node(value, nullptr, first_node);
    
    if (first_node != nullptr) {
        first_node->prev_ptr = new_node;
    }
    first_node = new_node;

    if (last_node == nullptr) {
        last_node = new_node;
    }
}

void DoubleLinkedList::addBack(const std::string& value) {
    auto* new_node = new Node(value, last_node, nullptr);

    if (last_node != nullptr) {
        last_node->next_ptr = new_node;
    }
    last_node = new_node;

    if (first_node == nullptr) {
        first_node = new_node;
    }
}

// --- Методы вставки ---

bool DoubleLinkedList::insertAfter(const std::string& target_value, const std::string& new_value) {
    Node* current = first_node;
    while (current != nullptr && current->info != target_value) {
        current = current->next_ptr;
    }

    if (current != nullptr) {
        auto* new_node = new Node(new_value, current, current->next_ptr);
        
        if (current->next_ptr != nullptr) {
            current->next_ptr->prev_ptr = new_node;
        } else {
            last_node = new_node;
        }
        current->next_ptr = new_node;
        return true;
    }
    return false;
}

bool DoubleLinkedList::insertBefore(const std::string& target_value, const std::string& new_value) {
    Node* current = first_node;
    while (current != nullptr && current->info != target_value) {
        current = current->next_ptr;
    }

    if (current != nullptr) {
        auto* new_node = new Node(new_value, current->prev_ptr, current);

        if (current->prev_ptr != nullptr) {
            current->prev_ptr->next_ptr = new_node;
        } else {
            first_node = new_node;
        }
        current->prev_ptr = new_node;
        return true;
    }
    return false;
}

// --- Методы удаления ---

void DoubleLinkedList::removeFront() {
    if (first_node == nullptr) return;

    Node* temp = first_node;
    first_node = first_node->next_ptr;

    if (first_node != nullptr) {
        first_node->prev_ptr = nullptr;
    } else {
        last_node = nullptr;
    }
    delete temp;
}

void DoubleLinkedList::removeBack() {
    if (last_node == nullptr) return;

    Node* temp = last_node;
    last_node = last_node->prev_ptr;

    if (last_node != nullptr) {
        last_node->next_ptr = nullptr;
    } else {
        first_node = nullptr;
    }
    delete temp;
}

bool DoubleLinkedList::removeAfter(const std::string& target_value) {
    Node* current = first_node;
    while (current != nullptr && current->info != target_value) {
        current = current->next_ptr;
    }

    if (current != nullptr && current->next_ptr != nullptr) {
        Node* node_to_delete = current->next_ptr;
        
        current->next_ptr = node_to_delete->next_ptr;
        if (node_to_delete->next_ptr != nullptr) {
            node_to_delete->next_ptr->prev_ptr = current;
        } else {
            last_node = current;
        }
        delete node_to_delete;
        return true;
    }
    return false;
}

bool DoubleLinkedList::removeBefore(const std::string& target_value) {
    Node* current = first_node;
    while (current != nullptr && current->info != target_value) {
        current = current->next_ptr;
    }

    if (current != nullptr && current->prev_ptr != nullptr) {
        Node* node_to_delete = current->prev_ptr;
        
        current->prev_ptr = node_to_delete->prev_ptr;
        if (node_to_delete->prev_ptr != nullptr) {
            node_to_delete->prev_ptr->next_ptr = current;
        } else {
            first_node = current;
        }
        delete node_to_delete;
        return true;
    }
    return false;
}

void DoubleLinkedList::removeValue(const std::string& value) {
    Node* current = first_node;
    while (current != nullptr) {
        if (current->info == value) {
            Node* temp = current;
            
            // Отсоединяем узел
            if (current->prev_ptr != nullptr) {
                current->prev_ptr->next_ptr = current->next_ptr;
            } else {
                first_node = current->next_ptr;
            }

            if (current->next_ptr != nullptr) {
                current->next_ptr->prev_ptr = current->prev_ptr;
            } else {
                last_node = current->prev_ptr;
            }

            current = current->next_ptr; // Переходим дальше перед удалением
            delete temp;
        } else {
            current = current->next_ptr;
        }
    }
}

// --- Поиск ---

bool DoubleLinkedList::contains(const std::string& value) const {
    Node* current = first_node;
    while (current != nullptr) {
        if (current->info == value) {
            return true;
        }
        current = current->next_ptr;
    }
    return false;
}

// --- Вывод ---

void DoubleLinkedList::showForward() const {
    std::cout << "Двусвязный список (вперед): ";
    Node* current = first_node;
    while (current != nullptr) {
        std::cout << current->info << " <-> ";
        current = current->next_ptr;
    }
    std::cout << "NULL" << std::endl;
}

void DoubleLinkedList::showBackward() const {
    std::cout << "Двусвязный список (назад): ";
    Node* current = last_node;
    while (current != nullptr) {
        std::cout << current->info << " <-> ";
        current = current->prev_ptr;
    }
    std::cout << "NULL" << std::endl;
}

// --- Работа с файлами ---

void DoubleLinkedList::readFile(const std::string& filename) {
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

void DoubleLinkedList::writeFile(const std::string& filename) const {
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
