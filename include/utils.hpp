#pragma once

#include <string>

namespace Console {
void clear();
void print(const std::string& message);
void println(const std::string& message);
void printInfo(const std::string& message);
void printError(const std::string& message);
void printSuccess(const std::string& message);
void printWarning(const std::string& message);
} // namespace Console

namespace Utils {
std::string toLower(std::string string);
std::string greetings();
} // namespace Utils
