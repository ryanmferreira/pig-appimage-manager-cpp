#include "scanApps.hpp"

#include "fileManagement.hpp"
#include "utils.hpp"

#include <filesystem>
#include <string>
#include <vector>

using namespace Console;

extern FileManagement fileManager;

std::vector<AppImageInfo> discoverInstalledApps(fs::path storagePath) {
	std::vector<AppImageInfo> installedApps;

	Console::printInfo("Scanning " + storagePath.string() + " folder...");

	if (!fs::exists(storagePath)) {
		printError("No default folder detected. Aborting program");

		return installedApps;
	}

	for (const fs::directory_entry& entry : fs::directory_iterator(storagePath)) {
		if (entry.is_directory()) {
			fs::path subFolder = entry.path();
			std::string appName = subFolder.filename().string();

			fs::path appBinaryPath;

			for (const fs::directory_entry& file : fs::directory_iterator(subFolder)) {
				fs::path extension = file.path().extension();

				if (Utils::toLower(extension.string()) == ".appimage") {
					appBinaryPath = file.path();
					break;
				}
			}

			if (!appBinaryPath.empty()) {
				AppImageInfo app;
				app.appName = appName;
				app.appPath = appBinaryPath;
				app.hasConfigFolder = fileManager.checkAppSandboxFolderExists(appBinaryPath, "config").ok;
				app.hasHomeFolder = fileManager.checkAppSandboxFolderExists(appBinaryPath, "home").ok;

				installedApps.push_back(app);
			}
		}
	}

	return installedApps;
}

void listInstalledApps() {
	std::vector<AppImageInfo> installedApps = discoverInstalledApps(fileManager.getOutputDirectoryPath());

	Console::println("\n> Installed AppImage apps:");

	if (installedApps.empty()) {
		Console::printInfo("No AppImage apps found in the default folder.");
		return;
	}

	for (const AppImageInfo& app : installedApps) {
		Console::println(" - " + app.appName + " (" + app.appPath.string() + ")");
	}
}