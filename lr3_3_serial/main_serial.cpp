#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "ArraySerial.h"
#include "ListSerial.h"
#include "StackQueueSerial.h"
#include "TreeSetSerial.h"

// Вспомогательная функция проверки
void check(bool condition, const std::string &msg) {
  if (!condition) {
    std::cerr << "[FAIL] " << msg << std::endl;
  } else {
    std::cout << "[OK]   " << msg << std::endl;
  }
}

// -----------------------------------------------------------------------
// DynamicArray
// -----------------------------------------------------------------------
void testArraySerial() {
  std::cout << "\n=== DynamicArray Serialization ===" << std::endl;

  ArraySerial arr;
  arr.push("alpha");
  arr.push("beta");
  arr.push("gamma");

  // TEXT
  arr.serializeText("/tmp/array_text.txt");
  ArraySerial arr_t;
  arr_t.deserializeText("/tmp/array_text.txt");
  check(arr_t.size() == 3, "Text: size == 3");
  check(arr_t.get(0) == "alpha", "Text: element[0] == alpha");
  check(arr_t.get(2) == "gamma", "Text: element[2] == gamma");

  // BINARY
  arr.serializeBinary("/tmp/array_bin.dat");
  ArraySerial arr_b;
  arr_b.deserializeBinary("/tmp/array_bin.dat");
  check(arr_b.size() == 3, "Binary: size == 3");
  check(arr_b.get(1) == "beta", "Binary: element[1] == beta");
}

// -----------------------------------------------------------------------
// LinkedList
// -----------------------------------------------------------------------
void testLinkedListSerial() {
  std::cout << "\n=== LinkedList Serialization ===" << std::endl;

  LinkedListSerial list;
  list.addBack("one");
  list.addBack("two");
  list.addBack("three");

  // TEXT
  list.serializeText("/tmp/ll_text.txt");
  LinkedListSerial list_t;
  list_t.deserializeText("/tmp/ll_text.txt");
  check(list_t.contains("one"), "Text: contains 'one'");
  check(list_t.contains("three"), "Text: contains 'three'");

  // BINARY
  list.serializeBinary("/tmp/ll_bin.dat");
  LinkedListSerial list_b;
  list_b.deserializeBinary("/tmp/ll_bin.dat");
  check(list_b.contains("two"), "Binary: contains 'two'");
}

// -----------------------------------------------------------------------
// DoubleLinkedList
// -----------------------------------------------------------------------
void testDLLSerial() {
  std::cout << "\n=== DoubleLinkedList Serialization ===" << std::endl;

  DoubleLinkedListSerial dll;
  dll.addBack("x");
  dll.addBack("y");
  dll.addBack("z");

  // TEXT
  dll.serializeText("/tmp/dll_text.txt");
  DoubleLinkedListSerial dll_t;
  dll_t.deserializeText("/tmp/dll_text.txt");
  check(dll_t.contains("x"), "Text: contains 'x'");
  check(dll_t.contains("z"), "Text: contains 'z'");

  // BINARY
  dll.serializeBinary("/tmp/dll_bin.dat");
  DoubleLinkedListSerial dll_b;
  dll_b.deserializeBinary("/tmp/dll_bin.dat");
  check(dll_b.contains("y"), "Binary: contains 'y'");
}

// -----------------------------------------------------------------------
// LifoStack
// -----------------------------------------------------------------------
void testStackSerial() {
  std::cout << "\n=== LifoStack Serialization ===" << std::endl;

  LifoStackSerial stack;
  stack.push("bottom");
  stack.push("middle");
  stack.push("top");

  // TEXT
  stack.serializeText("/tmp/stack_text.txt");
  LifoStackSerial stack_t;
  stack_t.deserializeText("/tmp/stack_text.txt");
  check(!stack_t.isEmpty(), "Text: not empty");

  // BINARY
  stack.serializeBinary("/tmp/stack_bin.dat");
  LifoStackSerial stack_b;
  stack_b.deserializeBinary("/tmp/stack_bin.dat");
  check(!stack_b.isEmpty(), "Binary: not empty");
}

// -----------------------------------------------------------------------
// FifoQueue
// -----------------------------------------------------------------------
void testQueueSerial() {
  std::cout << "\n=== FifoQueue Serialization ===" << std::endl;

  FifoQueueSerial queue;
  queue.enqueue("first");
  queue.enqueue("second");
  queue.enqueue("third");

  // TEXT
  queue.serializeText("/tmp/queue_text.txt");
  FifoQueueSerial queue_t;
  queue_t.deserializeText("/tmp/queue_text.txt");
  check(!queue_t.isEmpty(), "Text: not empty");
  check(queue_t.dequeue() == "first", "Text: FIFO order preserved (first)");

  // BINARY
  queue.serializeBinary("/tmp/queue_bin.dat");
  FifoQueueSerial queue_b;
  queue_b.deserializeBinary("/tmp/queue_bin.dat");
  check(!queue_b.isEmpty(), "Binary: not empty");
}

// -----------------------------------------------------------------------
// BinaryTree
// -----------------------------------------------------------------------
void testTreeSerial() {
  std::cout << "\n=== BinaryTree Serialization ===" << std::endl;

  BinaryTreeSerial tree;
  for (int v : {5, 3, 7, 1, 4, 6, 8})
    tree.insert(v);

  // TEXT
  tree.serializeText("/tmp/tree_text.txt");
  BinaryTreeSerial tree_t;
  tree_t.deserializeText("/tmp/tree_text.txt");
  check(tree_t.search(5), "Text: search(5)");
  check(tree_t.search(1), "Text: search(1)");
  check(!tree_t.search(99), "Text: not search(99)");

  // BINARY — эффективный int32_t формат
  tree.serializeBinary("/tmp/tree_bin.dat");
  BinaryTreeSerial tree_b;
  tree_b.deserializeBinary("/tmp/tree_bin.dat");
  check(tree_b.search(7), "Binary: search(7)");
  check(tree_b.search(8), "Binary: search(8)");
}

// -----------------------------------------------------------------------
// HashSet
// -----------------------------------------------------------------------
void testHashSetSerial() {
  std::cout << "\n=== HashSet Serialization ===" << std::endl;

  HashSetSerial hs;
  hs.add("apple");
  hs.add("banana");
  hs.add("cherry");

  // TEXT
  hs.serializeText("/tmp/hashset_text.txt");
  HashSetSerial hs_t;
  hs_t.deserializeText("/tmp/hashset_text.txt");
  check(hs_t.contains("apple"), "Text: contains 'apple'");
  check(hs_t.contains("cherry"), "Text: contains 'cherry'");
  check(hs_t.getSize() == 3, "Text: size == 3");

  // BINARY
  hs.serializeBinary("/tmp/hashset_bin.dat");
  HashSetSerial hs_b;
  hs_b.deserializeBinary("/tmp/hashset_bin.dat");
  check(hs_b.contains("banana"), "Binary: contains 'banana'");
  check(hs_b.getSize() == 3, "Binary: size == 3");
}

int main() {
  std::cout << "=== LR3 Задание 3: Сериализация/Десериализация ==="
            << std::endl;
  std::cout << "Форматы: TEXT (текстовый) и BINARY (бинарный)" << std::endl;

  testArraySerial();
  testLinkedListSerial();
  testDLLSerial();
  testStackSerial();
  testQueueSerial();
  testTreeSerial();
  testHashSetSerial();

  std::cout << "\n=== Все тесты завершены ===" << std::endl;
  return 0;
}
