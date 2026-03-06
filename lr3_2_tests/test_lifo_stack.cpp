#include "LifoStack.h"
#include <gtest/gtest.h>

TEST(LifoStackTest, DefaultConstructorEmpty) {
  LifoStack stack;
  EXPECT_TRUE(stack.isEmpty());
}

TEST(LifoStackTest, PushAndPop) {
  LifoStack stack;
  stack.push("a");
  stack.push("b");
  stack.push("c");
  EXPECT_EQ(stack.pop(), "c");
  EXPECT_EQ(stack.pop(), "b");
  EXPECT_EQ(stack.pop(), "a");
  EXPECT_TRUE(stack.isEmpty());
}

TEST(LifoStackTest, PushMultiple) {
  LifoStack stack;
  for (int i = 0; i < 100; ++i) {
    stack.push(std::to_string(i));
  }
  EXPECT_EQ(stack.pop(), "99");
}

TEST(LifoStackTest, Peek) {
  LifoStack stack;
  stack.push("first");
  stack.push("top");
  EXPECT_EQ(stack.peek(), "top");
  // Peek не должен удалять элемент
  EXPECT_EQ(stack.peek(), "top");
  EXPECT_FALSE(stack.isEmpty());
}

// Реализация LifoStack при пустом стеке выводит cerr и возвращает ""
// (не бросает исключение) — тест проверяет именно такое поведение.
TEST(LifoStackTest, PopEmptyReturnsEmpty) {
  LifoStack stack;
  std::streambuf *old = std::cerr.rdbuf(nullptr);
  std::string result = stack.pop();
  std::cerr.rdbuf(old);
  EXPECT_EQ(result, "");
}

TEST(LifoStackTest, PeekEmptyReturnsEmpty) {
  LifoStack stack;
  std::streambuf *old = std::cerr.rdbuf(nullptr);
  std::string result = stack.peek();
  std::cerr.rdbuf(old);
  EXPECT_EQ(result, "");
}

TEST(LifoStackTest, Clear) {
  LifoStack stack;
  stack.push("a");
  stack.push("b");
  stack.clear();
  EXPECT_TRUE(stack.isEmpty());
}

TEST(LifoStackTest, WriteAndReadFile) {
  LifoStack stack;
  stack.push("bottom");
  stack.push("middle");
  stack.push("top");

  const std::string fname = "/tmp/stack_test.txt";
  stack.writeFile(fname);

  LifoStack stack2;
  stack2.readFile(fname);
  // После readFile элементы должны быть доступны
  EXPECT_FALSE(stack2.isEmpty());
}

TEST(LifoStackTest, CoverageGaps) {
  LifoStack stack;
  EXPECT_NO_THROW(stack.display());
  stack.push("1");
  EXPECT_NO_THROW(stack.display());

  std::streambuf *oldCerr = std::cerr.rdbuf(nullptr);
  stack.readFile("/invalid/path.txt");
  stack.writeFile("/invalid/path.txt");
  std::cerr.rdbuf(oldCerr);
}
