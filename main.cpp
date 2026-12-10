#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

#include "CRC32.hpp"
#include "IO.hpp"

/// @brief Переписывает последние 4 байта значением value
void replaceLastFourBytes(std::vector<char> &data, uint32_t value) {
  std::copy_n(reinterpret_cast<const char *>(&value), 4, data.end() - 4);
}

/**
 * @brief Формирует новый вектор с тем же CRC32, добавляя в конец оригинального
 * строку injection и дополнительные 4 байта
 * @details При формировании нового вектора последние 4 байта не несут полезной
 * нагрузки и подбираются таким образом, чтобы CRC32 нового и оригинального
 * вектора совпадали
 * @param original оригинальный вектор
 * @param injection произвольная строка, которая будет добавлена после данных
 * оригинального вектора
 * @return новый вектор
 */
std::vector<char> hack(const std::vector<char> &original,
                       const std::string &injection) {
  const uint32_t originalCrc32 = crc32(original.data(), original.size());

  std::vector<char> result(original.size() + injection.size() + 4);
  auto it = std::copy(original.begin(), original.end(), result.begin());
  std::copy(injection.begin(), injection.end(), it);

  // Вычисляем crc32 для исходной строки с дополнением
  const uint32_t injectionCrc32 = crc32(result.data(), original.size() + injection.size());
  const size_t maxVal = std::numeric_limits<uint32_t>::max();
  
  for (size_t i = 0; i < maxVal; ++i) {
    // Вычисляем CRC32 добавки, начиная с известного current
    auto currentCrc32 = crc32(reinterpret_cast<const char *>(&i), 4, ~injectionCrc32);

    if (currentCrc32 == originalCrc32) {
      std::cout << "Success\n";
      // Заменяем последние четыре байта на значение i
      replaceLastFourBytes(result, uint32_t(i));
      std::cout << "Original crc32: " << originalCrc32 << std::endl;
      return result;
    }
    // Отображаем прогресс
    if (i % 1000 == 0) {
      std::cout << "progress: "
                << static_cast<double>(i) / static_cast<double>(maxVal)
                << std::endl;
    }
  }
  throw std::logic_error("Can't hack");
}

int main(int argc, char **argv) {
  if (argc != 3) {
    std::cerr << "Call with two args: " << argv[0]
              << " <input file> <output file>\n";
    return 1;
  }
  /*
  const char* test = "He-he-he";
  char head[5]{};
  std::copy_n(test, 5, head);
  char tail[3]{};
  std::copy_n(test + 5, 3, tail);
  std::cout << "Data:" << test << std::endl;
  std::cout << "CRC32 full:" << crc32(test, 8) << std::endl;
  std::cout << "Data head:" << head << std::endl;
  std::cout << "CRC32 head:" << crc32(head, 5) << std::endl;
  std::cout << "Data tail:" << tail << std::endl;
  std::cout << "CRC32 full with started CRC32 head:" << crc32(tail, 3, crc32(head, 5)) << std::endl;
  std::cout << "CRC32 full with started ~CRC32 head:" << crc32(tail, 3, ~crc32(head, 5)) << std::endl;
  return 0;
  */
  try {
    const std::vector<char> data = readFromFile(argv[1]);
    const std::vector<char> badData = hack(data, "He-he-he");
    writeToFile(argv[2], badData);
  } catch (std::exception &ex) {
    std::cerr << ex.what() << '\n';
    return 2;
  }
  return 0;
}
