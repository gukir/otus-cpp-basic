#include <iostream>
#include <thread>
#include <string>
#include <vector>

void do_sum(int end, int& result) {
	for (int i = 0; i <= end; ++i) {
		result += i;
	}
}

int main(int argc, char** argv) {

	if (argc < 3) {
		std::cout << "Usage: " << argv[0] << " n nthreads\n";
		return EXIT_FAILURE;
	}
	int n = std::stoi(argv[1]);
	if (n <= 0) {
		std::cerr << "n must be positive number\n";
		return EXIT_FAILURE;
	}
	int n_threads = std::stoi(argv[2]);
	if (n_threads < 1) {
		std::cerr << "nthreads must be positive number\n";
		return EXIT_FAILURE;
	}

	int sum = 0;
	do_sum(n, sum);
	std::cout << "single thread mode result: " << sum*n_threads << std::endl;

	sum = 0;
	std::vector<std::thread> threads;
	threads.reserve(n_threads);
	for(int i = 0; i < n_threads; ++i) {
		threads.emplace_back(
			std::thread{do_sum, n, std::ref(sum)}
		);
	}

	for(auto& t : threads) {
		t.join();
	}

	std::cout << "n threads mode result: " << sum << std::endl;

}