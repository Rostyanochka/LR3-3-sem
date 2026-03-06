#include "ArrayLinkedList.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

ArrayLinkedList::ArrayLinkedList() : head(-1), free_head(-1) {}

ArrayLinkedList::~ArrayLinkedList() { clear(); }

void ArrayLinkedList::clear() {
  elements.clear();
  head = -1;
  free_head = -1;
}

int ArrayLinkedList::allocateNode(const std::string &value) {
  if (free_head != -1) {
    int idx = free_head;
    free_head = elements[idx].next;
    elements[idx].data = value;
    elements[idx].next = -1;
    return idx;
  }
  // No free nodes, push back to vector
  Node new_node;
  new_node.data = value;
  new_node.next = -1;
  elements.push_back(new_node);
  return elements.size() - 1;
}

void ArrayLinkedList::freeNode(int index) {
  if (index < 0 || index >= static_cast<int>(elements.size()))
    return;
  elements[index].data = "";        // clean up
  elements[index].next = free_head; // link to previous free nodes
  free_head = index;
}

void ArrayLinkedList::addFront(const std::string &value) {
  int idx = allocateNode(value);
  elements[idx].next = head;
  head = idx;
}

void ArrayLinkedList::addBack(const std::string &value) {
  int idx = allocateNode(value);
  if (head == -1) {
    head = idx;
    return;
  }
  int curr = head;
  while (elements[curr].next != -1) {
    curr = elements[curr].next;
  }
  elements[curr].next = idx;
}

void ArrayLinkedList::remove(const std::string &value) {
  int curr = head;
  int prev = -1;

  while (curr != -1) {
    if (elements[curr].data == value) {
      if (prev == -1) {
        head = elements[curr].next;
      } else {
        elements[prev].next = elements[curr].next;
      }
      int to_free = curr;
      curr = elements[curr].next; // Continue if we want to remove all? Actually
                                  // we remove first occurrence.
      freeNode(to_free);
      return; // Only removing first match
    }
    prev = curr;
    curr = elements[curr].next;
  }
}

bool ArrayLinkedList::contains(const std::string &value) const {
  int curr = head;
  while (curr != -1) {
    if (elements[curr].data == value) {
      return true;
    }
    curr = elements[curr].next;
  }
  return false;
}

void ArrayLinkedList::display() const {
  if (head == -1) {
    std::cout << "List is empty.\n";
    return;
  }
  int curr = head;
  while (curr != -1) {
    std::cout << elements[curr].data << " ";
    curr = elements[curr].next;
  }
  std::cout << std::endl;
}

int ArrayLinkedList::size() const {
  int count = 0;
  int curr = head;
  while (curr != -1) {
    count++;
    curr = elements[curr].next;
  }
  return count;
}

void ArrayLinkedList::readFile(const std::string &filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Could not open file: " << filename << std::endl;
    return;
  }
  std::string line;
  while (std::getline(file, line)) {
    addBack(line);
  }
  file.close();
}

void ArrayLinkedList::writeFile(const std::string &filename) const {
  std::ofstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Could not open file for writing: " << filename << std::endl;
    return;
  }
  int curr = head;
  while (curr != -1) {
    file << elements[curr].data << "\n";
    curr = elements[curr].next;
  }
  file.close();
}
