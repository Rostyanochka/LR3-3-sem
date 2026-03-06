#include "DynamicArray.h"
#include <gtest/gtest.h>

// --- Конструктор и базовое состояние ---
TEST(DynamicArrayTest, DefaultConstructor) {
  DynamicArray arr;
  EXPECT_EQ(arr.size(), 0);
  EXPECT_TRUE(arr.isEmpty());
}

TEST(DynamicArrayTest, CustomSizeConstructor) {
  DynamicArray arr(20);
  EXPECT_EQ(arr.size(), 0);
  EXPECT_TRUE(arr.isEmpty());
}

// --- push / get ---
TEST(DynamicArrayTest, PushAndGet) {
  DynamicArray arr;
  arr.push("hello");
  arr.push("world");
  EXPECT_EQ(arr.size(), 2);
  EXPECT_EQ(arr.get(0), "hello");
  EXPECT_EQ(arr.get(1), "world");
}

TEST(DynamicArrayTest, PushManyAutoResize) {
  DynamicArray arr(2);
  for (int i = 0; i < 20; ++i) {
    arr.push(std::to_string(i));
  }
  EXPECT_EQ(arr.size(), 20);
  EXPECT_EQ(arr.get(0), "0");
  EXPECT_EQ(arr.get(19), "19");
}

// --- insertAt ---
TEST(DynamicArrayTest, InsertAtFront) {
  DynamicArray arr;
  arr.push("b");
  arr.push("c");
  arr.insertAt(0, "a");
  EXPECT_EQ(arr.get(0), "a");
  EXPECT_EQ(arr.get(1), "b");
  EXPECT_EQ(arr.size(), 3);
}

TEST(DynamicArrayTest, InsertAtMiddle) {
  DynamicArray arr;
  arr.push("a");
  arr.push("c");
  arr.insertAt(1, "b");
  EXPECT_EQ(arr.get(1), "b");
  EXPECT_EQ(arr.get(2), "c");
}

TEST(DynamicArrayTest, InsertAtEnd) {
  DynamicArray arr;
  arr.push("a");
  arr.insertAt(1, "b");
  EXPECT_EQ(arr.get(1), "b");
  EXPECT_EQ(arr.size(), 2);
}

// --- removeAt ---
TEST(DynamicArrayTest, RemoveAtFront) {
  DynamicArray arr;
  arr.push("a");
  arr.push("b");
  arr.push("c");
  arr.removeAt(0);
  EXPECT_EQ(arr.get(0), "b");
  EXPECT_EQ(arr.size(), 2);
}

TEST(DynamicArrayTest, RemoveAtMiddle) {
  DynamicArray arr;
  arr.push("a");
  arr.push("b");
  arr.push("c");
  arr.removeAt(1);
  EXPECT_EQ(arr.get(0), "a");
  EXPECT_EQ(arr.get(1), "c");
  EXPECT_EQ(arr.size(), 2);
}

TEST(DynamicArrayTest, RemoveAtLast) {
  DynamicArray arr;
  arr.push("a");
  arr.push("b");
  arr.removeAt(1);
  EXPECT_EQ(arr.size(), 1);
  EXPECT_EQ(arr.get(0), "a");
}

// --- set ---
TEST(DynamicArrayTest, Set) {
  DynamicArray arr;
  arr.push("old");
  arr.set(0, "new");
  EXPECT_EQ(arr.get(0), "new");
}

// --- clear ---
TEST(DynamicArrayTest, Clear) {
  DynamicArray arr;
  arr.push("a");
  arr.push("b");
  arr.clear();
  EXPECT_EQ(arr.size(), 0);
  EXPECT_TRUE(arr.isEmpty());
}

// --- isEmpty ---
TEST(DynamicArrayTest, IsEmptyAfterRemove) {
  DynamicArray arr;
  arr.push("x");
  arr.removeAt(0);
  EXPECT_TRUE(arr.isEmpty());
}

// --- get out of bounds ---
// Реализация выводит cerr и возвращает "" (не бросает исключение).
TEST(DynamicArrayTest, GetOutOfBoundsReturnsEmpty) {
  DynamicArray arr;
  arr.push("a");
  std::streambuf *old = std::cerr.rdbuf(nullptr);
  std::string r1 = arr.get(5);
  std::string r2 = arr.get(-1);
  std::cerr.rdbuf(old);
  EXPECT_EQ(r1, "");
  EXPECT_EQ(r2, "");
}

// --- Файловые операции ---
TEST(DynamicArrayTest, WriteAndReadFile) {
  DynamicArray arr;
  arr.push("alpha");
  arr.push("beta");
  arr.push("gamma");

  const std::string fname = "/tmp/da_test.txt";
  arr.writeFile(fname);

  DynamicArray arr2;
  arr2.readFile(fname);

  EXPECT_EQ(arr2.size(), 3);
  EXPECT_EQ(arr2.get(0), "alpha");
  EXPECT_EQ(arr2.get(1), "beta");
  EXPECT_EQ(arr2.get(2), "gamma");
}

TEST(DynamicArrayTest, CoverageGaps) {
  DynamicArray da;
  testing::internal::CaptureStdout();
  da.display();
  std::string output = testing::internal::GetCapturedStdout();
  
  da.push("1");
  testing::internal::CaptureStdout();
  da.display();
  output = testing::internal::GetCapturedStdout();

  std::streambuf *oldCerr = std::cerr.rdbuf(nullptr);
  da.insertAt(-1, "bad");
  da.insertAt(99, "bad");
  da.set(-1, "bad");
  da.set(99, "bad");
  da.removeAt(-1);
  da.removeAt(99);
  
  da.readFile("/invalid/file/path.txt");
  da.writeFile("/invalid/file/path.txt");
  std::cerr.rdbuf(oldCerr);
}
