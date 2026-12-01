#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace motivation {

	template <typename T>
	bool is_even(T value) {
		return value % T{2};
	}

	void example() {

		std::vector<int> values = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

		{
			bool contains_even = std::any_of(values.cbegin(), values.cend(), is_even<int>);
			std::cout << "contains_even with function = " << std::boolalpha << contains_even << std::endl;
		}

		{
			bool contains_even = std::any_of(
				values.cbegin(),
				values.cend(),
				[](int value) {
					return value % 2;
				});
			std::cout << "contains_even with lambda = " << std::boolalpha << contains_even << std::endl;
		}
	}

}

namespace details {

	void example() {

		{
			auto lambda_without_parameters = []() { std::cout << "Hello from lambda_without_parameters" << std::endl; };
			std::cout << "after lambda_without_parameters creation" << std::endl;
			lambda_without_parameters();
			std::cout << "after lambda_without_parameters call" << std::endl;
		}

		{
			auto lambda_with_auto_parameter = [](auto value) { std::cout << "Hello from lambda_with_auto_parameter. value = " << value << std::endl; };
			lambda_with_auto_parameter(42);
			lambda_with_auto_parameter(3.1415);
			lambda_with_auto_parameter("C-string");
			lambda_with_auto_parameter(std::string{"string"});
		}

		{
			int value = 42;
			auto lambda_with_capture_by_value = [value]() {
				std::cout << "Hello from lambda_with_capture_by_value. value = " << value << std::endl;
			};
			std::cout << "value before changing = " << value << std::endl;
			value++;
			std::cout << "value after changing = " << value << std::endl;
			lambda_with_capture_by_value();
		}

		{
			int value = 42;
			auto lambda_with_capture_by_ref = [&value]() {
				std::cout << "Hello from lambda_with_capture_by_ref. value = " << value << std::endl;
			};
			std::cout << "value before changing = " << value << std::endl;
			value++;
			std::cout << "value after changing = " << value << std::endl;
			lambda_with_capture_by_ref();
		}
	}

}

int main(int, char **) {

	motivation::example();

	details::example();

	return 0;
}