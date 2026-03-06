#ifndef ARRAY_SERIAL_H
#define ARRAY_SERIAL_H

/**
 * ArraySerial.h — Подкласс DynamicArray с поддержкой
 * бинарной и текстовой сериализации (Задание 3 ЛР3).
 */

#include "../lr3_1/DynamicArray.h"
#include "Serializer.h"
#include <vector>

class ArraySerial : public DynamicArray {
public:
  using DynamicArray::DynamicArray;

  /** Коллектор: собирает все элементы в вектор для сериализации. */
  std::vector<std::string> toVector() const {
    std::vector<std::string> v;
    for (int i = 0; i < size(); ++i)
      v.push_back(get(i));
    return v;
  }

  /** Заполняет массив из вектора строк. */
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

#endif // ARRAY_SERIAL_H
