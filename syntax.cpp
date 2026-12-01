#include <iostream>
#include <thread>

namespace basics {

	void test_func() {
		std::cout << std::this_thread::get_id << " start!" << std::endl;
		std::this_thread::sleep_for(std::chrono::seconds(1));
		std::cout << std::this_thread::get_id << " end!" << std::endl;
	}

	// void example_wrong() {
	// 	std::thread thr{test_func};
	// }

	void example_good_join() {
		std::thread thr{test_func};
		thr.join();
		std::cout << "after thr.join()" << std::endl;
	}

	void example_good_detach() {
		std::thread thr{test_func};
		thr.detach();
		std::cout << "after thr.detach()" << std::endl;

		std::this_thread::sleep_for(std::chrono::seconds(5));
	}
}

namespace parameters {

	void test_func_by_value(int parameter) {
		std::cout << "parameter = " << parameter << std::endl;
	}

	void example_by_value() {
		int value = 42;
		std::thread thr{test_func_by_value, value};
		thr.join();
	}

	void test_func_by_reference(const int &parameter) {
		std::this_thread::sleep_for( std::chrono::seconds(2) );
		std::cout << "parameter = " << parameter << std::endl;
		
	}

	void example_by_reference() {
		int value = 42;
		std::cout << "example_by_reference. value = " << value << std::endl;
		std::thread thr{test_func_by_reference, value};
		value = 56;
		std::cout << "example_by_reference. value after thread start = " << value << std::endl;
		thr.join();
	}

}

namespace return_value {

	int some_complex_function() {
		return 42;
	}

	void example() {
		std::thread thr{some_complex_function};
		thr.join();

		// int result = thr.... !? // It is not possible :(
	}

}

namespace other {

	struct Functor {
		void operator()(int value) {
			std::cout << "Functor::operator() call with value = " << value << std::endl;
		}
	};

	void example_with_functor() {
		Functor functor;
		std::thread thr{functor, 42};
		thr.join();
	}

	void example_with_lambda() {
		std::thread thr{ [](){std::cout << "lambda call" << std::endl; } };
		thr.join();
	}

}

int main() {

	basics::example_good_join();
	basics::example_good_detach();

	parameters::example_by_value();
	parameters::example_by_reference();

	return 0;
}
