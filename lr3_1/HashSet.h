#ifndef HASHSET_H
#define HASHSET_H

#include <string>
#include <iostream>
#include <vector>

class HashSet {
private:
    struct Node {
        std::string value;
        Node* next;

        Node(std::string val, Node* next_node = nullptr) 
            : value(std::move(val)), next(next_node) {}
    };

    std::vector<Node*> buckets;
    int size;
    int capacity;
    static const int INITIAL_CAPACITY = 16;

    int hashFunction(const std::string& value) const;
    void resize();

public:
    HashSet();
    ~HashSet();

    void add(const std::string& value);      // SETADD
    bool remove(const std::string& value);   // SETDEL
    bool contains(const std::string& value) const; // SETAT
    
    void printAll() const;
    void clear();
    [[nodiscard]] int getSize() const;
};

#endif // HASHSET_H
