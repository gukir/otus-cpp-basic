// Count number of prime numbers less then input parameter

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <future>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

bool is_prime(int n) {
	if (n < 2) {
		return false;
	}

	for (int i = 2; i < n; ++i) {
		if (n % i == 0) {
			return false;
		}
	}
	return true;
}

void count_primes(int begin, int end) {
	int count = 0;
	int current = begin;
	while (current != end) {
		count += is_prime(current++);
	}
	std::cout << "[" << count << "] primes between [" << begin << "] and [" << end << "]" << std::endl;
}


// M threads
// 0 .. N
// 

int main(int argc, char *argv[]) {
	if (argc < 2) {
		std::cout << "Usage: " << argv[0] << " n [nthreads]\n";
		return EXIT_FAILURE;
	}

	int n = std::stoi(argv[1]); // 0 .. n
	if (n <= 0) {
		std::cerr << "n must be positive number\n";
		return EXIT_FAILURE;
	}

	int n_threads = (argc > 2) ? std::stoi(argv[2]) : std::thread::hardware_concurrency();
	if (n_threads < 1) {
		std::cerr << "nthreads must be positive number\n";
		return EXIT_FAILURE;
	}

	// [0...n/3]     [n/3+1 .. n/3*2]       [n/3*2+1 .. n]
	// 0..100     101..200    201..300

	int batch_size = n / n_threads;
	std::vector<std::thread> tasks;

	std::chrono::time_point start = std::chrono::high_resolution_clock::now();
	for (int i = 2; i < n; i += batch_size) {
		tasks.emplace_back(
			std::thread{count_primes, i, std::min(n, i + batch_size)}
		);
	}

	for(auto& th : tasks) th.join();

	std::chrono::time_point end = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> elapsed = end - start;
	std::cout << "It tooks " << elapsed.count() << " seconds with " << n_threads
		 << " threads\n";

	return 0;
}


// $ count_primes 500000 1
// [41538] primes between [2] and [500000]
// It tooks 43.6874 seconds with 1 threads

// $ count_primes 500000 4
// [11734] primes between [2] and [125002]
// [10310] primes between [125002] and [250002]
// [9860] primes between [250002] and [375002]
// [9634] primes between [375002] and [500000]
// It tooks 23.7613 seconds with 4 threads
