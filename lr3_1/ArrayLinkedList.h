#pragma once

#include <string>
#include <vector>

// Array-based Singly Linked List (Односвязный массив)
class ArrayLinkedList {
private:
  struct Node {
    std::string data;
    int next;
  };
  std::vector<Node> elements;
  int head;
  int free_head;

  int allocateNode(const std::string &value);
  void freeNode(int index);

public:
  ArrayLinkedList();
  ~ArrayLinkedList();

  void addFront(const std::string &value);
  void addBack(const std::string &value);
  void remove(const std::string &value);
  bool contains(const std::string &value) const;
  void display() const;

  int size() const;
  void clear();

  void readFile(const std::string &filename);
  void writeFile(const std::string &filename) const;
};
