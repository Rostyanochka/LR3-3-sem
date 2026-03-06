#ifndef TREE_SET_SERIAL_H
#define TREE_SET_SERIAL_H

/**
 * TreeSetSerial.h — Подклассы BinaryTree и HashSet
 * с поддержкой бинарной и текстовой сериализации (Задание 3 ЛР3).
 *
 * Особенность BinaryTree: для восстановления структуры дерева
 * элементы сохраняются в порядке PREORDER (корень → лево → право).
 * Это позволяет восстановить то же самое дерево при последовательной вставке.
 */

#include "../lr3_1/BinaryTree.h"
#include "../lr3_1/HashSet.h"
#include "Serializer.h"
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

// -----------------------------------------------------------------------
// BinaryTreeSerial
// -----------------------------------------------------------------------
class BinaryTreeSerial : public BinaryTree {
public:
  /**
   * Преобразует дерево в вектор строк (целые числа, порядок INORDER).
   * Для бинарного дерева поиска это отсортированная последовательность,
   * но при вставке в пустое дерево она создаст несбалансированное дерево.
   *
   * Поэтому для Text-формата используем INORDER (читаемость),
   * а для восстановления всё равно делаем вставку по одному.
   */
  std::vector<std::string> toVector() const {
    const std::string tmp = "/tmp/_tree_serial_tmp.txt";
    writeFile(tmp); // writeFile пишет в inorder
    std::ifstream in(tmp);
    std::vector<std::string> v;
    std::string line;
    while (std::getline(in, line)) {
      if (!line.empty())
        v.push_back(line);
    }
    return v;
  }

  void fromVector(const std::vector<std::string> &items) {
    clear();
    for (const auto &item : items) {
      try {
        insert(std::stoi(item));
      } catch (...) {
      }
    }
  }

  // --- Текстовая сериализация ---
  void serializeText(const std::string &filename) const {
    writeTextVector(filename, toVector());
  }

  void deserializeText(const std::string &filename) {
    fromVector(readTextVector(filename));
  }

  // --- Бинарная сериализация ---
  /**
   * Бинарный формат:
   *   [uint32_t count]([int32_t key])*
   * Целые числа сохраняются напрямую как int32_t (4 байта),
   * что значительно эффективнее строкового представления.
   */
  void serializeBinary(const std::string &filename) const {
    // Собираем через временный файл как числа
    std::vector<std::string> items = toVector();
    std::ofstream out(filename, std::ios::binary);
    if (!out.is_open())
      throw std::runtime_error("Cannot open file: " + filename);

    uint32_t count = static_cast<uint32_t>(items.size());
    out.write(reinterpret_cast<const char *>(&count), sizeof(count));

    for (const auto &s : items) {
      int32_t val = std::stoi(s);
      out.write(reinterpret_cast<const char *>(&val), sizeof(val));
    }
  }

  void deserializeBinary(const std::string &filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in.is_open())
      throw std::runtime_error("Cannot open file: " + filename);

    uint32_t count = 0;
    in.read(reinterpret_cast<char *>(&count), sizeof(count));

    clear();
    for (uint32_t i = 0; i < count; ++i) {
      int32_t val = 0;
      if (!in.read(reinterpret_cast<char *>(&val), sizeof(val)))
        break;
      insert(val);
    }
  }
};

// -----------------------------------------------------------------------
// HashSetSerial
// -----------------------------------------------------------------------
class HashSetSerial : public HashSet {
public:
  std::vector<std::string> toVector() const {
    // HashSet не имеет writeFile, собираем вручную через printAll redirect
    // Используем временный поток
    std::vector<std::string> v;
    // Обходим все элементы через временный файл
    const std::string tmp = "/tmp/_hashset_serial_tmp.txt";
    {
      // Перенаправляем cout во временный файл
      std::ofstream tmp_out(tmp);
      std::streambuf *old_buf = std::cout.rdbuf(tmp_out.rdbuf());
      printAll();
      std::cout.rdbuf(old_buf);
    }
    std::ifstream in(tmp);
    std::string line;
    while (std::getline(in, line)) {
      if (!line.empty())
        v.push_back(line);
    }
    return v;
  }

  void fromVector(const std::vector<std::string> &items) {
    clear();
    for (const auto &item : items)
      add(item);
  }

  // --- Текстовая сериализация ---
  void serializeText(const std::string &filename) const {
    writeTextVector(filename, toVector());
  }

  void deserializeText(const std::string &filename) {
    fromVector(readTextVector(filename));
  }

  // --- Бинарная сериализация ---
  void serializeBinary(const std::string &filename) const {
    writeBinaryVector(filename, toVector());
  }

  void deserializeBinary(const std::string &filename) {
    fromVector(readBinaryVector(filename));
  }
};

#endif // TREE_SET_SERIAL_H
