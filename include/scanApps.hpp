#pragma once

#include <filesystem>
#include <vector>

namespace fs = std::filesystem;

struct AppImageInfo {
	std::string appName;
	fs::path appPath;
	bool hasHomeFolder = false;
	bool hasConfigFolder = false;
};

std::vector<AppImageInfo> discoverInstalledApps(fs::path storagePath);
void listInstalledApps();