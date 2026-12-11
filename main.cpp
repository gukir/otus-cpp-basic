#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>
#include <thread>
#include <mutex>
#include <cstring>

#include "CRC32.hpp"
#include "IO.hpp"

constexpr uint64_t max_val = std::numeric_limits<uint32_t>::max();
constexpr uint64_t total_vals = max_val + 1ULL;
constexpr uint64_t chunk = 10000000;

struct SearchState {
  std::mutex state_mutex;
  std::mutex io_mutex;
  uint64_t next_suffix = 0;
  uint64_t checked_counter = 0;
  bool found = false;
  uint32_t winning_value = 0;
};
/// @brief Переписывает последние 4 байта значением value
void replaceLastFourBytes(std::vector<char> &data, uint32_t value) {
  std::copy_n(reinterpret_cast<const char *>(&value), 4, data.end() - 4);
}

// @brief Функция возвращает истину, если равны контрольные суммы при добавке suffix
bool checkSuffix(uint32_t suffix, uint32_t part_crc32, uint32_t target_crc32){
  char suffix_bytes[4];
  std::memcpy(suffix_bytes, &suffix, sizeof(suffix_bytes));
  const uint32_t current_crc32 = crc32(suffix_bytes, sizeof(suffix_bytes), ~part_crc32);
  return current_crc32 == target_crc32;
}

bool claimRange(SearchState& state, uint64_t& out_start, uint64_t& out_end) {
  std::lock_guard<std::mutex> lock(state.state_mutex);
  if (state.found || state.next_suffix > max_val) return false;

  out_start = state.next_suffix;
  out_end = std::min(out_start + chunk, total_vals);
  state.next_suffix = out_end;
  return true;
}

void processSlice(uint64_t range_start, uint64_t range_end,
                  uint32_t part_crc32, uint32_t target_crc32,
                  SearchState& state) {
  uint32_t num_checked = 0;
  uint64_t total_checked = 0;
  uint32_t checked_suffix = 0;
  for (uint64_t i = range_start; i < range_end; ++i) {
    checked_suffix = static_cast<uint32_t>(i);
    if (checkSuffix(checked_suffix, part_crc32, target_crc32)){
      std::lock_guard<std::mutex> lock(state.state_mutex);
      state.winning_value = checked_suffix;
      state.found = true;
      state.checked_counter += num_checked + 1ULL;
      break;
    }
    ++num_checked;
    if (num_checked > 1000) {
      {
        std::lock_guard<std::mutex> lock(state.state_mutex);
        state.checked_counter += num_checked;
        total_checked = state.checked_counter;
        if (state.found) break;
      }
      num_checked = 0;
      {
        std::lock_guard<std::mutex> io_lock(state.io_mutex);
        std::cout << "progress: "
                  << static_cast<double>(total_checked) / static_cast<double>(total_vals)
                  << std::endl;
      }
    }
  }
  if (num_checked){
    std::lock_guard<std::mutex> lock(state.state_mutex);
    state.checked_counter += num_checked;
  }
}

void workerLoop(uint32_t part_crc32, uint32_t target_crc32,
                SearchState &state) {
  uint64_t range_start = 0;
  uint64_t range_end = 0;

  while (claimRange(state, range_start, range_end)) {
    processSlice(range_start, range_end, part_crc32, target_crc32, state);
  }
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

  SearchState state;
  
  const unsigned int hwThreads = std::thread::hardware_concurrency();
  const unsigned int numThreads = std::max(1u, hwThreads);
  std::vector<std::thread> threads;
  threads.reserve(numThreads);
  for (unsigned int t = 0; t < numThreads; ++t) {
    threads.emplace_back(workerLoop, injectionCrc32, originalCrc32, std::ref(state));
  }
  
  for (auto& t : threads) {
    t.join();
  }

  if (!state.found) {
    throw std::logic_error("Can't hack");
  }

  std::cout << "Success\n";
  replaceLastFourBytes(result, state.winning_value);
  return result;
}

int main(int argc, char **argv) {
  if (argc != 3) {
    std::cerr << "Call with two args: " << argv[0]
              << " <input file> <output file>\n";
    return 1;
  }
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