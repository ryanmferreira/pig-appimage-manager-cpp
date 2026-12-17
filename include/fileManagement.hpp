#pragma once

#include <cstdlib>
#include <filesystem>
#include <string>

namespace fs = std::filesystem;

enum class LogLevel {
	Info,
	Success,
	Warning,
	Error
};

struct FileResult {
	bool ok;
	LogLevel level;
	std::string message;
};

class FileManagement {
  public:
	const std::string user = std::getenv("USER") ? std::getenv("USER") : "";
	const std::string home = std::getenv("HOME") ? std::getenv("HOME") : "";

	fs::path defaultLocation = "Programs/AppImage";
	fs::path defaultStoragePath = fs::path(home) / defaultLocation;

	fs::path outputDirectoryPath = defaultStoragePath;

	FileResult createFolder(const fs::path& filePath);

	FileResult copyFile(const fs::path& sourcePath);
	FileResult giveExecPermissions(const fs::path& filePath);

	FileResult createAppSandboxFolder(const fs::path& filePath, const std::string& folderName);
	FileResult removeAppSandboxFolder(const fs::path& filePath, const std::string& folderName);
	FileResult checkAppSandboxFolderExists(const fs::path& filePath, const std::string& folderName);

	FileResult launchApp(const fs::path& filePath);

	FileResult openAppFolder(const fs::path& filePath);

	FileResult deleteFileOrFolder(const fs::path& filePath);
	FileResult purgeApp(const fs::path& filePath);
};