#include "main.hpp"

#include "arguments.hpp"
#include "config.hpp"
#include "fileManagement.hpp"
#include "ui/mainWindow.hpp"
#include "utils.hpp"

Config config;

void checkDefaultFolder() {
	if (!fs::exists(fileManager.getOutputDirectoryPath())) {
		Console::println("> Default folder not detected. Creating a new one: ");

		fileManager.createFolder(fileManager.getOutputDirectoryPath());
	}
}

int main(int argc, char* argv[]) {
	Console::println(Utils::greeting());

	config.createConfigFile();

	checkDefaultFolder();

	if (argc <= 1) {
		return MainWindow::launchMainWindow(argc, argv);
	} else {
		validateArguments(argc, argv);
	}

	return 0;
}