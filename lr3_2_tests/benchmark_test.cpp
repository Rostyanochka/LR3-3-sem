/**
 * benchmark_test.cpp
 *
 * Бенчмарки производительности структур данных (ЛР3, Задание 2).
 * Используется стандартная библиотека <chrono> совместно с Google Test.
 *
 * Каждый бенчмарк:
 *   - выполняет N операций,
 *   - измеряет суммарное время в мкс,
 *   - записывает результат через RecordProperty (виден в XML-отчёте),
 *   - выводит строку "[BENCH] StructName::Op  N ops  X µs  avg Y ns/op".
 */

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>

#include "BinaryTree.h"
#include "DoubleLinkedList.h"
#include "DynamicArray.h"
#include "FifoQueue.h"
#include "HashSet.h"
#include "LifoStack.h"
#include "LinkedList.h"
#include <gtest/gtest.h>

// ─── Вспомогательный макрос ──────────────────────────────────────────────────

#define BENCH_START() auto _t0 = std::chrono::high_resolution_clock::now()

#define BENCH_END(name, ops)                                                   \
  do {                                                                         \
    auto _t1 = std::chrono::high_resolution_clock::now();                      \
    auto _us =                                                                 \
        std::chrono::duration_cast<std::chrono::microseconds>(_t1 - _t0)       \
            .count();                                                          \
    double _ns = (_us * 1000.0) / (ops);                                       \
    RecordProperty("bench_" name "_ops", std::to_string(ops));                 \
    RecordProperty("bench_" name "_us", std::to_string(_us));                  \
    RecordProperty("bench_" name "_ns_op",                                     \
                   std::to_string(static_cast<long>(_ns)));                    \
    std::cout << "[BENCH] " << name << "  " << (ops) << " ops  " << _us        \
              << " µs  avg " << static_cast<long>(_ns) << " ns/op\n";          \
  } while (0)

static constexpr int N_OPS = 10'000; // количество операций в каждом бенчмарке

// ─── DynamicArray
// ─────────────────────────────────────────────────────────────

TEST(BenchmarkDynamicArray, Push) {
  DynamicArray arr;
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i)
    arr.push(std::to_string(i));
  BENCH_END("DynamicArray::push", N_OPS);
  EXPECT_EQ(arr.size(), N_OPS);
}

TEST(BenchmarkDynamicArray, Get) {
  DynamicArray arr;
  for (int i = 0; i < N_OPS; ++i)
    arr.push(std::to_string(i));
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i)
    arr.get(i % N_OPS);
  BENCH_END("DynamicArray::get", N_OPS);
}

TEST(BenchmarkDynamicArray, InsertAtFront) {
  DynamicArray arr;
  BENCH_START();
  for (int i = 0; i < 1000; ++i)
    arr.insertAt(0, std::to_string(i));
  BENCH_END("DynamicArray::insertAt(0)", 1000);
  EXPECT_EQ(arr.size(), 1000);
}

// ─── LinkedList
// ───────────────────────────────────────────────────────────────

TEST(BenchmarkLinkedList, AddBack) {
  LinkedList ll;
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i)
    ll.addBack(std::to_string(i));
  BENCH_END("LinkedList::addBack", N_OPS);
}

TEST(BenchmarkLinkedList, AddFront) {
  LinkedList ll;
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i)
    ll.addFront(std::to_string(i));
  BENCH_END("LinkedList::addFront", N_OPS);
}

TEST(BenchmarkLinkedList, Contains) {
  LinkedList ll;
  for (int i = 0; i < 1000; ++i)
    ll.addBack(std::to_string(i));
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i)
    ll.contains(std::to_string(i % 1000));
  BENCH_END("LinkedList::contains", N_OPS);
}

// ─── DoubleLinkedList
// ─────────────────────────────────────────────────────────

TEST(BenchmarkDoubleLinkedList, AddBack) {
  DoubleLinkedList dll;
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i)
    dll.addBack(std::to_string(i));
  BENCH_END("DoubleLinkedList::addBack", N_OPS);
}

TEST(BenchmarkDoubleLinkedList, AddFront) {
  DoubleLinkedList dll;
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i)
    dll.addFront(std::to_string(i));
  BENCH_END("DoubleLinkedList::addFront", N_OPS);
}

// ─── LifoStack
// ────────────────────────────────────────────────────────────────

TEST(BenchmarkLifoStack, Push) {
  LifoStack s;
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i)
    s.push(std::to_string(i));
  BENCH_END("LifoStack::push", N_OPS);
}

TEST(BenchmarkLifoStack, PushPop) {
  LifoStack s;
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i) {
    s.push("item");
    s.pop();
  }
  BENCH_END("LifoStack::push+pop", N_OPS);
  EXPECT_TRUE(s.isEmpty());
}

// ─── FifoQueue
// ────────────────────────────────────────────────────────────────

TEST(BenchmarkFifoQueue, Enqueue) {
  FifoQueue q;
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i)
    q.enqueue(std::to_string(i));
  BENCH_END("FifoQueue::enqueue", N_OPS);
}

TEST(BenchmarkFifoQueue, EnqueueDequeue) {
  FifoQueue q;
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i) {
    q.enqueue("item");
    q.dequeue();
  }
  BENCH_END("FifoQueue::enqueue+dequeue", N_OPS);
  EXPECT_TRUE(q.isEmpty());
}

// ─── BinaryTree
// ───────────────────────────────────────────────────────────────

TEST(BenchmarkBinaryTree, Insert) {
  BinaryTree bt;
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i)
    bt.insert(i);
  BENCH_END("BinaryTree::insert (sequential)", N_OPS);
}

TEST(BenchmarkBinaryTree, InsertRandom) {
  BinaryTree bt;
  std::srand(42);
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i)
    bt.insert(std::rand() % (N_OPS * 10));
  BENCH_END("BinaryTree::insert (random)", N_OPS);
}

TEST(BenchmarkBinaryTree, Search) {
  BinaryTree bt;
  for (int i = 0; i < 1000; ++i)
    bt.insert(i);
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i)
    bt.search(i % 1000);
  BENCH_END("BinaryTree::search", N_OPS);
}

// ─── HashSet
// ──────────────────────────────────────────────────────────────────

TEST(BenchmarkHashSet, Add) {
  HashSet hs;
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i)
    hs.add(std::to_string(i));
  BENCH_END("HashSet::add", N_OPS);
}

TEST(BenchmarkHashSet, Contains) {
  HashSet hs;
  for (int i = 0; i < 1000; ++i)
    hs.add(std::to_string(i));
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i)
    hs.contains(std::to_string(i % 1000));
  BENCH_END("HashSet::contains", N_OPS);
}

TEST(BenchmarkHashSet, AddRemove) {
  HashSet hs;
  BENCH_START();
  for (int i = 0; i < N_OPS; ++i) {
    hs.add(std::to_string(i % 100));
    hs.remove(std::to_string(i % 100));
  }
  BENCH_END("HashSet::add+remove", N_OPS);
}
