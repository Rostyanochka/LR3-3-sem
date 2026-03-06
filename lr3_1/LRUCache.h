#pragma once

#include <list>
#include <string>
#include <unordered_map>

// Least Recently Used (LRU) Cache
class LRUCache {
private:
  int capacity;
  std::list<std::pair<std::string, std::string>> cacheList;
  std::unordered_map<std::string,
                     std::list<std::pair<std::string, std::string>>::iterator>
      cacheMap;

public:
  LRUCache(int capacity = 10);
  ~LRUCache();

  void put(const std::string &key, const std::string &value);
  std::string get(const std::string &key);
  void remove(const std::string &key);
  bool contains(const std::string &key) const;

  void display() const;
  int size() const;
  void clear();

  void readFile(const std::string &filename);
  void writeFile(const std::string &filename) const;
};
