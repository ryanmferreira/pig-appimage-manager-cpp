#pragma once

#include <filesystem>
#include <vector>

namespace fs = std::filesystem;

struct AppImageApp {
	std::string appName;
	fs::path appPath;
};

std::vector<AppImageApp> scanInstalledApps(fs::path defaultFolder);
void loadInstalledApps();