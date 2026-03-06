#include "HashSet.h"

HashSet::HashSet() : size(0), capacity(INITIAL_CAPACITY) {
    buckets.resize(capacity, nullptr);
}

HashSet::~HashSet() {
    clear();
}

void HashSet::clear() {
    for (int i = 0; i < capacity; ++i) {
        Node* current = buckets[i];
        while (current != nullptr) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
        buckets[i] = nullptr;
    }
    size = 0;
}

int HashSet::hashFunction(const std::string& value) const {
    unsigned int hash = 0;
    for (char c : value) {
        hash = (hash * 31) + c;
    }
    return hash % capacity;
}

void HashSet::resize() {
    int newCapacity = capacity * 2;
    std::vector<Node*> newBuckets(newCapacity, nullptr);
    
    // Перехеширование
    for (int i = 0; i < capacity; ++i) {
        Node* current = buckets[i];
        while (current != nullptr) {
            Node* next = current->next; // Сохраняем следующий
            
            // Вычисляем новый индекс для текущего узла
            unsigned int newHash = 0;
            for (char c : current->value) newHash = (newHash * 31) + c;
            int newIndex = newHash % newCapacity;

            // Вставляем в начало нового списка
            current->next = newBuckets[newIndex];
            newBuckets[newIndex] = current;
            
            current = next;
        }
    }
    buckets = std::move(newBuckets);
    capacity = newCapacity;
}

void HashSet::add(const std::string& value) {
    if (contains(value)) return;

    if (size >= capacity * 0.75) {
        resize();
    }

    int index = hashFunction(value);
    buckets[index] = new Node(value, buckets[index]);
    size++;
}

bool HashSet::remove(const std::string& value) {
    int index = hashFunction(value);
    Node* current = buckets[index];
    Node* prev = nullptr;

    while (current != nullptr) {
        if (current->value == value) {
            if (prev == nullptr) {
                buckets[index] = current->next;
            } else {
                prev->next = current->next;
            }
            delete current;
            size--;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

bool HashSet::contains(const std::string& value) const {
    int index = hashFunction(value);
    Node* current = buckets[index];
    while (current != nullptr) {
        if (current->value == value) return true;
        current = current->next;
    }
    return false;
}

void HashSet::printAll() const {
    for (int i = 0; i < capacity; ++i) {
        Node* current = buckets[i];
        while (current != nullptr) {
            std::cout << current->value << std::endl;
            current = current->next;
        }
    }
}

int HashSet::getSize() const {
    return size;
}
