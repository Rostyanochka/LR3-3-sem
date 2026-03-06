#ifndef SERIALIZER_H
#define SERIALIZER_H

/**
 * Serializer.h — Утилиты бинарной и текстовой сериализации структур данных.
 *
 * Задание 3 (ЛР3): Реализация сериализации/десериализации данных
 * бинарного и текстового форматов.
 *
 * Поддерживаемые структуры:
 *   DynamicArray, LinkedList, DoubleLinkedList, LifoStack, FifoQueue,
 *   BinaryTree (через собственные методы), HashSet.
 *
 * Форматы:
 *   TEXT   — человекочитаемый текстовый файл (каждая запись на новой строке)
 *   BINARY — бинарный файл (длина строки как uint32_t + сырые байты)
 */

#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

// -----------------------------------------------------------------------
// Низкоуровневые примитивы бинарного чтения/записи
// -----------------------------------------------------------------------

/**
 * Записывает строку в бинарный поток:
 *   [uint32_t len][len байт данных]
 */
inline void writeBinaryString(std::ofstream &out, const std::string &s) {
  uint32_t len = static_cast<uint32_t>(s.size());
  out.write(reinterpret_cast<const char *>(&len), sizeof(len));
  out.write(s.data(), len);
}

/**
 * Читает строку из бинарного потока (формат см. writeBinaryString).
 * Бросает std::runtime_error при ошибке.
 */
inline std::string readBinaryString(std::ifstream &in) {
  uint32_t len = 0;
  if (!in.read(reinterpret_cast<char *>(&len), sizeof(len))) {
    throw std::runtime_error("Binary read error: cannot read length");
  }
  std::string s(len, '\0');
  if (!in.read(s.data(), len)) {
    throw std::runtime_error("Binary read error: cannot read data");
  }
  return s;
}

/**
 * Записывает uint32_t в бинарный поток.
 */
inline void writeBinaryUInt32(std::ofstream &out, uint32_t v) {
  out.write(reinterpret_cast<const char *>(&v), sizeof(v));
}

/**
 * Читает uint32_t из бинарного потока.
 */
inline uint32_t readBinaryUInt32(std::ifstream &in) {
  uint32_t v = 0;
  if (!in.read(reinterpret_cast<char *>(&v), sizeof(v))) {
    throw std::runtime_error("Binary read error: cannot read uint32");
  }
  return v;
}

// -----------------------------------------------------------------------
// Текстовая сериализация — вспомогательные примитивы
// -----------------------------------------------------------------------

/**
 * Записывает вектор строк в текстовый файл (каждая строка — один элемент).
 * Первая строка — количество элементов (для корректной десериализации).
 */
inline void writeTextVector(const std::string &filename,
                            const std::vector<std::string> &items) {
  std::ofstream out(filename);
  if (!out.is_open())
    throw std::runtime_error("Cannot open file: " + filename);
  out << items.size() << "\n";
  for (const auto &item : items) {
    out << item << "\n";
  }
}

/**
 * Читает вектор строк из текстового файла, записанного writeTextVector.
 */
inline std::vector<std::string> readTextVector(const std::string &filename) {
  std::ifstream in(filename);
  if (!in.is_open())
    throw std::runtime_error("Cannot open file: " + filename);
  size_t count = 0;
  in >> count;
  in.ignore(); // пропустить '\n' после числа
  std::vector<std::string> items;
  items.reserve(count);
  std::string line;
  while (std::getline(in, line)) {
    items.push_back(line);
  }
  return items;
}

/**
 * Записывает вектор строк в бинарный файл.
 *  Формат: [uint32_t count]([uint32_t len][data])*
 */
inline void writeBinaryVector(const std::string &filename,
                              const std::vector<std::string> &items) {
  std::ofstream out(filename, std::ios::binary);
  if (!out.is_open())
    throw std::runtime_error("Cannot open file: " + filename);
  writeBinaryUInt32(out, static_cast<uint32_t>(items.size()));
  for (const auto &item : items) {
    writeBinaryString(out, item);
  }
}

/**
 * Читает вектор строк из бинарного файла (формат см. writeBinaryVector).
 */
inline std::vector<std::string> readBinaryVector(const std::string &filename) {
  std::ifstream in(filename, std::ios::binary);
  if (!in.is_open())
    throw std::runtime_error("Cannot open file: " + filename);
  uint32_t count = readBinaryUInt32(in);
  std::vector<std::string> items;
  items.reserve(count);
  for (uint32_t i = 0; i < count; ++i) {
    items.push_back(readBinaryString(in));
  }
  return items;
}

#endif // SERIALIZER_H
