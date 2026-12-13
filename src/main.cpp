#include "main.hpp"

#include "arguments.hpp"
#include "fileManagement.hpp"
#include "ui/mainWindow.hpp"
#include "utils.hpp"

#include <filesystem>

void checkDefaultFolder() {
	if (!fs::exists(fm.outputDirectoryPath)) {
		Console::println("> Default folder not detected. Creating a new one: ");

		fm.createFolder(fm.outputDirectoryPath);
	}
}

int main(int argc, char* argv[]) {
	Console::println(Utils::greetings());

	checkDefaultFolder();

	if (argc <= 1) {
		return MainWindow::initializeWindow(argc, argv);
	} else {
		validateArguments(argc, argv);
	}

	return 0;
}