#ifndef STACK_QUEUE_SERIAL_H
#define STACK_QUEUE_SERIAL_H

/**
 * StackQueueSerial.h — Подклассы LifoStack и FifoQueue
 * с поддержкой бинарной и текстовой сериализации (Задание 3 ЛР3).
 */

#include "../lr3_1/FifoQueue.h"
#include "../lr3_1/LifoStack.h"
#include "Serializer.h"
#include <fstream>
#include <string>
#include <vector>

// -----------------------------------------------------------------------
// LifoStackSerial
// -----------------------------------------------------------------------
class LifoStackSerial : public LifoStack {
public:
  /**
   * Собирает элементы стека в вектор через временный файл.
   * Порядок: от дна к вершине (как записан writeFile).
   */
  std::vector<std::string> toVector() const {
    const std::string tmp = "/tmp/_stack_serial_tmp.txt";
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
      push(item);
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
// FifoQueueSerial
// -----------------------------------------------------------------------
class FifoQueueSerial : public FifoQueue {
public:
  std::vector<std::string> toVector() const {
    const std::string tmp = "/tmp/_queue_serial_tmp.txt";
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
      enqueue(item);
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

#endif // STACK_QUEUE_SERIAL_H
