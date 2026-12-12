#include "main.hpp"

#include "arguments.hpp"
#include "fileManagement.hpp"
#include "ui/mainWindow.hpp"
#include "utils.hpp"

#include <cctype>
#include <filesystem>

using namespace Console;

FileManagement fm;

void checkDefaultFolder() {
	if (!fs::exists(fm.outputDirectoryPath)) {
		Console::println("> Default folder not detected. Creating a new one: ");

		fm.createFolder(fm.outputDirectoryPath);
	}
}

std::string greetings() {
	std::string user = fm.user;

	std::string name;

	if (!user.empty()) {
		user[0] = static_cast<char>(std::toupper(user[0]));
		name = user;
	} else {
		name = "User";
	}

	return "> Hello, " + name + "!";
}

int main(int argc, char* argv[]) {
	Console::println(greetings());

	checkDefaultFolder();

	if (argc <= 1) {
		return MainWindow::initializeWindow(argc, argv);
	} else {
		validateArguments(argc, argv);
	}

	return 0;
}