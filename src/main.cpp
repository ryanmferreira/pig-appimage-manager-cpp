#include <cctype>
#include <filesystem>

#include "arguments.hpp"
#include "fileManagement.hpp"
#include "main.hpp"
#include "utils.hpp"

using namespace Console;

FileManagement fm;

void checkDefaultFolder() {
  if (!fs::exists(fm.folderPath)) {
    Console::println("> Default folder not detected. Creating a new one: ");

    fm.createFolder(fm.folderPath);
  }
}

int main(int argc, char *argv[]) {
  Console::println(greetings());

  checkDefaultFolder();

  validateArguments(argc, argv);

  return 0;
}

std::string greetings() {
  std::string user = fm.user;

  user[0] = std::toupper(user[0]);
  std::string name = user;

  return "> Hello, " + name + "!";
}
