#include "scanApps.hpp"

#include "fileManagement.hpp"
#include "utils.hpp"

#include <filesystem>
#include <string>
#include <vector>

using namespace Console;

extern FileManagement fm;

std::vector<AppImageApp> scanInstalledApps(fs::path defaultFolder) {
	std::vector<AppImageApp> installedApps;

	Console::printInfo("Scanning " + defaultFolder.string() + " folder...");

	if (!fs::exists(defaultFolder)) {
		printError("No default folder detected. Aborting program");

		return installedApps;
	}

	for (const fs::directory_entry& entry : fs::directory_iterator(defaultFolder)) {
		if (entry.is_directory()) {
			fs::path subFolder = entry.path();
			std::string appName = subFolder.filename().string();

			fs::path expectedBinary;

			for (const fs::directory_entry& file : fs::directory_iterator(subFolder)) {
				fs::path extension = file.path().extension();

				if (Utils::toLower(extension.string()) == ".appimage") {
					expectedBinary = file.path();
					break;
				}
			}

			if (!expectedBinary.empty()) {
				AppImageApp app;
				app.appName = appName;
				app.appPath = expectedBinary;
				app.hasConfigFolder = fm.checkAppSandboxFolderExists(expectedBinary, "config").ok;
				app.hasHomeFolder = fm.checkAppSandboxFolderExists(expectedBinary, "home").ok;

				installedApps.push_back(app);
			}
		}
	}

	return installedApps;
}

void loadInstalledApps() {
	std::vector<AppImageApp> installedApps = scanInstalledApps(fm.outputDirectoryPath);

	Console::println("\n> Installed AppImage apps:");

	if (installedApps.empty()) {
		Console::printInfo("No AppImage apps found in the default folder.");
		return;
	}

	for (const AppImageApp& app : installedApps) {
		Console::println(" - " + app.appName + " (" + app.appPath.string() + ")");
	}
}