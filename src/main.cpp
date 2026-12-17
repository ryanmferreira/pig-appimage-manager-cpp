#include "main.hpp"

#include "arguments.hpp"
#include "fileManagement.hpp"
#include "ui/mainWindow.hpp"
#include "utils.hpp"

#include <filesystem>

void checkDefaultFolder() {
	if (!fs::exists(fileManager.outputDirectoryPath)) {
		Console::println("> Default folder not detected. Creating a new one: ");

		fileManager.createFolder(fileManager.outputDirectoryPath);
	}
}

int main(int argc, char* argv[]) {
	Console::println(Utils::greeting());

	checkDefaultFolder();

	if (argc <= 1) {
		return MainWindow::launchMainWindow(argc, argv);
	} else {
		validateArguments(argc, argv);
	}

	return 0;
}