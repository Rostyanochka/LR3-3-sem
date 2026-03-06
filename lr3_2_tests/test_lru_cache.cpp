#include "LRUCache.h"
#include <gtest/gtest.h>

TEST(LRUCacheTest, BasicOperationsAndEviction) {
  LRUCache cache(2);
  cache.put("1", "one");
  cache.put("2", "two");
  EXPECT_EQ(cache.get("1"), "one"); // 1 is now most recently used

  cache.put("3", "three"); // This should evict 2
  EXPECT_FALSE(cache.contains("2"));
  EXPECT_TRUE(cache.contains("1"));
  EXPECT_TRUE(cache.contains("3"));

  EXPECT_EQ(cache.size(), 2);
}

TEST(LRUCacheTest, ExceptionsAndCoverage) {
  LRUCache cache(2);
  EXPECT_THROW(cache.get("missing"), std::runtime_error);

  EXPECT_NO_THROW(cache.display());
  cache.put("a", "b");
  EXPECT_NO_THROW(cache.display());

  cache.remove("a");
  EXPECT_FALSE(cache.contains("a"));

  std::streambuf *oldCerr = std::cerr.rdbuf(nullptr);
  cache.readFile("/invalid/path.txt");
  cache.writeFile("/invalid/path.txt");
  std::cerr.rdbuf(oldCerr);
}
