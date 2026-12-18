#include "arguments.hpp"

#include "fileManagement.hpp"
#include "scanApps.hpp"
#include "utils.hpp"

#include <filesystem>
#include <string>

using namespace Console;

extern FileManagement fileManager;

void handleHelp() {
	Console::print("\n> Available commands:\n"
				   " help          - Display this help message\n"
				   " copy <source> - Copy a file to the default folder\n"
				   " open <file>   - Open a file\n"
				   " show          - Display installed apps.\n"
				   " delete <file> - Delete a file\n"
				   " home <file>   - Create a .home folder for the specified app\n"
				   " version	   - Display the version of the program\n");
}

void handleInvalidCommand() {
	Console::printError("You typed an invalid command.");
}
void handleVersion() {
	Console::print("PIG AppImage Manager v0.1.0\n");
}

void validateArguments(int argc, char* argv[]) {
	std::string validCommands[] = {"copy", "open", "home", "delete", "show", "help", "--help", "-h", "version", "--version", "-v"};

	bool isValidCommand = false;

	for (const std::string& cmd : validCommands) {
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
		listInstalledApps();
		return;
	} else if (command == "version" || command == "--version" || command == "-v") {
		handleVersion();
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
		fileManager.copyFile(targetPath);
	} else if (command == "open") {
		fileManager.launchApp(targetPath);
	} else if (command == "delete") {
		fileManager.purgeApp(targetPath);
	} else if (command == "home") {
		fileManager.createAppSandboxFolder(targetPath, "home");
	}
}