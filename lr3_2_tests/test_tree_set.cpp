#include "TreeSet.h"
#include <gtest/gtest.h>

TEST(TreeSetTest, BasicOperationsAndCoverage) {
  TreeSet set;

  EXPECT_NO_THROW(set.display());

  set.add("banana");
  set.add("apple");
  set.add("cherry");
  set.add("apple"); // Duplicate shouldn't change size

  EXPECT_EQ(set.size(), 3);
  EXPECT_TRUE(set.contains("apple"));
  EXPECT_TRUE(set.contains("banana"));
  EXPECT_TRUE(set.contains("cherry"));
  EXPECT_FALSE(set.contains("missing"));

  EXPECT_NO_THROW(set.display());

  set.remove("banana");  // Remove root
  set.remove("missing"); // Remove non-existent
  EXPECT_FALSE(set.contains("banana"));
  EXPECT_EQ(set.size(), 2);

  std::streambuf *oldCerr = std::cerr.rdbuf(nullptr);
  set.readFile("/invalid/path.txt");
  set.writeFile("/invalid/path.txt");
  std::cerr.rdbuf(oldCerr);

  const std::string temp_file = "/tmp/tree_set_test.txt";
  set.writeFile(temp_file);
  TreeSet set2;
  set2.readFile(temp_file);
  EXPECT_TRUE(set2.contains("apple"));
  EXPECT_TRUE(set2.contains("cherry"));
  EXPECT_EQ(set2.size(), 2);
}

TEST(TreeSetTest, RemoveExtensive) {
  TreeSet set;
  set.add("2");
  set.add("1");
  set.add("3");
  set.remove("1");
  set.remove("3");
  set.remove("2");
  EXPECT_EQ(set.size(), 0);
}
