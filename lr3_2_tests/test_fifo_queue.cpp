#include "FifoQueue.h"
#include <gtest/gtest.h>

TEST(FifoQueueTest, DefaultConstructorEmpty) {
  FifoQueue queue;
  EXPECT_TRUE(queue.isEmpty());
}

TEST(FifoQueueTest, EnqueueAndDequeue) {
  FifoQueue queue;
  queue.enqueue("first");
  queue.enqueue("second");
  queue.enqueue("third");
  EXPECT_EQ(queue.dequeue(), "first");
  EXPECT_EQ(queue.dequeue(), "second");
  EXPECT_EQ(queue.dequeue(), "third");
  EXPECT_TRUE(queue.isEmpty());
}

TEST(FifoQueueTest, FifoOrder) {
  FifoQueue queue;
  for (int i = 1; i <= 5; ++i) {
    queue.enqueue(std::to_string(i));
  }
  for (int i = 1; i <= 5; ++i) {
    EXPECT_EQ(queue.dequeue(), std::to_string(i));
  }
}

TEST(FifoQueueTest, Front) {
  FifoQueue queue;
  queue.enqueue("a");
  queue.enqueue("b");
  EXPECT_EQ(queue.front(), "a");
  // front не должен удалять элемент
  EXPECT_EQ(queue.front(), "a");
  EXPECT_FALSE(queue.isEmpty());
}

// Реализация FifoQueue при пустой очереди выводит cerr и возвращает "".
// Тесты проверяют это поведение.
TEST(FifoQueueTest, DequeueEmptyReturnsEmpty) {
  FifoQueue queue;
  std::streambuf *old = std::cerr.rdbuf(nullptr);
  std::string result = queue.dequeue();
  std::cerr.rdbuf(old);
  EXPECT_EQ(result, "");
}

TEST(FifoQueueTest, FrontEmptyReturnsEmpty) {
  FifoQueue queue;
  std::streambuf *old = std::cerr.rdbuf(nullptr);
  std::string result = queue.front();
  std::cerr.rdbuf(old);
  EXPECT_EQ(result, "");
}

TEST(FifoQueueTest, Clear) {
  FifoQueue queue;
  queue.enqueue("a");
  queue.enqueue("b");
  queue.clear();
  EXPECT_TRUE(queue.isEmpty());
}

TEST(FifoQueueTest, EnqueueAfterClear) {
  FifoQueue queue;
  queue.enqueue("a");
  queue.clear();
  queue.enqueue("b");
  EXPECT_EQ(queue.dequeue(), "b");
}

TEST(FifoQueueTest, WriteAndReadFile) {
  FifoQueue queue;
  queue.enqueue("x");
  queue.enqueue("y");
  queue.enqueue("z");

  const std::string fname = "/tmp/queue_test.txt";
  queue.writeFile(fname);

  FifoQueue queue2;
  queue2.readFile(fname);
  EXPECT_FALSE(queue2.isEmpty());
}

TEST(FifoQueueTest, CoverageGaps) {
  FifoQueue queue;
  EXPECT_NO_THROW(queue.display());
  queue.enqueue("1");
  EXPECT_NO_THROW(queue.display());

  std::streambuf *oldCerr = std::cerr.rdbuf(nullptr);
  queue.readFile("/invalid/path.txt");
  queue.writeFile("/invalid/path.txt");
  std::cerr.rdbuf(oldCerr);
}
