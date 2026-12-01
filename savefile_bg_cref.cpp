// Find a problem in this code

#include <cstddef>
#include <fstream>
#include <iostream>
#include <iterator>
#include <ostream>
#include <thread>
#include <vector>

#if defined(__linux__) || defined(__APPLE__)
const char *null = "/dev/null";
#elif defined(_WIN32)
const char *null = "NUL";
#else
#error platform not supportedd
#endif

template<typename T>
struct ref {
	T& r;
};

// std::ref

std::thread savefile_bg(const std::string &filename, ref<std::vector<char>> buffer) {
	return std::thread(
		[]( std::ref<std::vector<char>> buffer, const std::string filename) {
			std::ofstream out(filename);
			out.write(buffer.data(), buffer.size());
			out.close();
			std::clog << "File written\n";
		},
		buffer, filename);
}



int main() {
	std::vector<char> buffer(10 * 4096 * 4096, 'A');
	std::thread bg_task = savefile_bg(null, buffer);
	bg_task.detach();
	std::getchar();
}