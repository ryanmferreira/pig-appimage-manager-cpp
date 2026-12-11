#include <filesystem>

#include "arguments.hpp"
#include "fileManagement.hpp"
#include "scanApps.hpp"
#include "utils.hpp"

using namespace Console;

extern FileManagement fm;

void handleHelp() {
  Console::print(
      "\n> Available commands:\n"
      " help          - Display this help message\n"
      " copy <source> - Copy a file to the default folder\n"
      " open <file>   - Open a file\n"
      " show          - Display installed apps.\n"
      " delete <file> - Delete a file\n"
      " home <file>   - Create a .home folder for the specified app\n");
}

void handleInvalidCommand() {
  Console::printError("You typed an invalid command.");
}

void validateArguments(int argc, char *argv[]) {
  std::string validCommands[] = {"copy", "open", "home",   "delete",
                                 "show", "help", "--help", "-h"};

  bool isValidCommand = false;

  if (argc < 2) {
    Console::println("\n> No command provided. Use 'help' to see available commands.");
    return;
  }

  for (const auto &cmd : validCommands) {
    if (cmd == argv[1]) {
      isValidCommand = true;
      break;
    }
  }

  if (!isValidCommand) {
    handleInvalidCommand();
    handleHelp();
    return;
  }

  std::string command = argv[1];

  if (command == "help" || command == "--help" || command == "-h") {
    handleHelp();
    return;
  } else if (command == "show") {
    loadInstalledApps();
    return;
  }

  if (argc < 3) {
    Console::printError(command + " requires a file path.");
    Console::printInfo("Usage: pig " + command + " <path>");
    return;
  }

  fs::path targetPath = argv[2];

  if (command == "copy") {
    Console::println("\n> Adding file to apps folder...");
    fm.copyFile(targetPath);
  } else if (command == "open") {
    fm.openFile(targetPath);
  } else if (command == "delete") {
    fm.deleteFile(targetPath);
  } else if (command == "home") {
    fm.createAppHomeFolder(targetPath);
  }
}