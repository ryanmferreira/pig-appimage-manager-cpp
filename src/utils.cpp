#include "utils.hpp"

#include <iostream>

namespace Console {
void clear() {
	std::cout << "\033[2J\033[H" << std::flush;
}

void print(const std::string& message) {
	std::cout << message;
}

void println(const std::string& message) {
	std::cout << message << "\n";
}

void printError(const std::string& message) {
	std::cerr << "\033[1;31m" << "> ERROR: " << message << "\033[0m" << "\n";
}

void printWarning(const std::string& message) {
	std::cout << "\033[1;33m" << "> WARNING: " << message << "\033[0m" << "\n";
}

void printSuccess(const std::string& message) {
	std::cout << "\033[1;32m" << "> SUCCESS: " << message << "\033[0m" << "\n";
}

void printInfo(const std::string& message) {
	std::cout << "\033[1;34m" << "> INFO: " << message << "\033[0m" << "\n";
}

} // namespace Console

namespace Utils {
std::string toLower(std::string string) {
	std::string toLower = string;

	for (char& x : toLower) {
		x = static_cast<char>(tolower(static_cast<unsigned char>(x)));
	}

	return toLower;
}

} // namespace Utils