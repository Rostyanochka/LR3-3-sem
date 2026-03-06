#include "LRUCache.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

LRUCache::LRUCache(int capacity) : capacity(capacity > 0 ? capacity : 10) {}

LRUCache::~LRUCache() { clear(); }

void LRUCache::put(const std::string &key, const std::string &value) {
  auto it = cacheMap.find(key);
  if (it != cacheMap.end()) {
    it->second->second = value;
    cacheList.splice(cacheList.begin(), cacheList, it->second);
    return;
  }

  if (cacheList.size() >= static_cast<size_t>(capacity)) {
    auto last = cacheList.back();
    cacheMap.erase(last.first);
    cacheList.pop_back();
  }
  cacheList.push_front({key, value});
  cacheMap[key] = cacheList.begin();
}

std::string LRUCache::get(const std::string &key) {
  auto it = cacheMap.find(key);
  if (it == cacheMap.end()) {
    throw std::runtime_error("Key not found");
  }
  cacheList.splice(cacheList.begin(), cacheList, it->second);
  return it->second->second;
}

void LRUCache::remove(const std::string &key) {
  auto it = cacheMap.find(key);
  if (it != cacheMap.end()) {
    cacheList.erase(it->second);
    cacheMap.erase(it);
  }
}

bool LRUCache::contains(const std::string &key) const {
  return cacheMap.find(key) != cacheMap.end();
}

void LRUCache::display() const {
  if (cacheList.empty()) {
    std::cout << "Cache is empty.\n";
    return;
  }
  for (const auto &kv : cacheList) {
    std::cout << "[" << kv.first << ":" << kv.second << "] ";
  }
  std::cout << std::endl;
}

int LRUCache::size() const { return cacheList.size(); }

void LRUCache::clear() {
  cacheList.clear();
  cacheMap.clear();
}

void LRUCache::readFile(const std::string &filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Could not open file: " << filename << std::endl;
    return;
  }
  std::string key, value;
  while (file >> key >> value) {
    put(key, value);
  }
  file.close();
}

void LRUCache::writeFile(const std::string &filename) const {
  std::ofstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Could not open file for writing: " << filename << std::endl;
    return;
  }
  // Writing from least recently used to most to preserve order when reading
  // back
  for (auto it = cacheList.rbegin(); it != cacheList.rend(); ++it) {
    file << it->first << " " << it->second << "\n";
  }
  file.close();
}
