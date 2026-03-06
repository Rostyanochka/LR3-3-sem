#ifndef LIST_SERIAL_H
#define LIST_SERIAL_H

/**
 * ListSerial.h — Подклассы LinkedList и DoubleLinkedList
 * с поддержкой бинарной и текстовой сериализации (Задание 3 ЛР3).
 */

#include "../lr3_1/DoubleLinkedList.h"
#include "../lr3_1/LinkedList.h"
#include "Serializer.h"
#include <fstream>
#include <string>
#include <vector>

// -----------------------------------------------------------------------
// LinkedListSerial
// -----------------------------------------------------------------------
class LinkedListSerial : public LinkedList {
public:
  /** Собирает все элементы в вектор (обход с помощью временного файла). */
  std::vector<std::string> toVector() const {
    // Используем временный файл для чтения элементов
    const std::string tmp = "/tmp/_ll_serial_tmp.txt";
    writeFile(tmp);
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
    for (const auto &item : items)
      addBack(item);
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

// -----------------------------------------------------------------------
// DoubleLinkedListSerial
// -----------------------------------------------------------------------
class DoubleLinkedListSerial : public DoubleLinkedList {
public:
  std::vector<std::string> toVector() const {
    const std::string tmp = "/tmp/_dll_serial_tmp.txt";
    writeFile(tmp);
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
    for (const auto &item : items)
      addBack(item);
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

#endif // LIST_SERIAL_H
