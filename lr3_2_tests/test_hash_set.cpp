#include "HashSet.h"
#include <gtest/gtest.h>

TEST(HashSetTest, DefaultConstructorEmpty) {
  HashSet hs;
  EXPECT_EQ(hs.getSize(), 0);
}

TEST(HashSetTest, AddAndContains) {
  HashSet hs;
  hs.add("apple");
  hs.add("banana");
  EXPECT_TRUE(hs.contains("apple"));
  EXPECT_TRUE(hs.contains("banana"));
  EXPECT_EQ(hs.getSize(), 2);
}

TEST(HashSetTest, AddDuplicate) {
  HashSet hs;
  hs.add("hello");
  hs.add("hello"); // Дубликат
  EXPECT_EQ(hs.getSize(), 1);
}

TEST(HashSetTest, ContainsNotFound) {
  HashSet hs;
  hs.add("x");
  EXPECT_FALSE(hs.contains("y"));
}

TEST(HashSetTest, Remove) {
  HashSet hs;
  hs.add("a");
  hs.add("b");
  bool ok = hs.remove("a");
  EXPECT_TRUE(ok);
  EXPECT_FALSE(hs.contains("a"));
  EXPECT_TRUE(hs.contains("b"));
  EXPECT_EQ(hs.getSize(), 1);
}

TEST(HashSetTest, RemoveNotExisting) {
  HashSet hs;
  hs.add("a");
  bool ok = hs.remove("z");
  EXPECT_FALSE(ok);
  EXPECT_EQ(hs.getSize(), 1);
}

TEST(HashSetTest, Clear) {
  HashSet hs;
  hs.add("a");
  hs.add("b");
  hs.add("c");
  hs.clear();
  EXPECT_EQ(hs.getSize(), 0);
  EXPECT_FALSE(hs.contains("a"));
}

TEST(HashSetTest, AutoResizeOnManyElements) {
  HashSet hs;
  // Вставляем > 12 (75% от 16) элементов, чтобы спровоцировать resize
  for (int i = 0; i < 30; ++i) {
    hs.add("item" + std::to_string(i));
  }
  EXPECT_EQ(hs.getSize(), 30);
  for (int i = 0; i < 30; ++i) {
    EXPECT_TRUE(hs.contains("item" + std::to_string(i)));
  }
}

TEST(HashSetTest, AddAfterRemove) {
  HashSet hs;
  hs.add("key");
  hs.remove("key");
  hs.add("key");
  EXPECT_TRUE(hs.contains("key"));
  EXPECT_EQ(hs.getSize(), 1);
}

TEST(HashSetTest, PrintAllDoesNotCrash) {
  HashSet hs;
  hs.add("alpha");
  hs.add("beta");
  EXPECT_NO_THROW(hs.printAll());
}

TEST(HashSetTest, PrintEmptyDoesNotCrash) {
  HashSet hs;
  EXPECT_NO_THROW(hs.printAll());
}

TEST(HashSetTest, CoverageGaps) {
  HashSet hs;
  hs.remove("non-existent");
  hs.add("a");
  hs.remove("b");
}
