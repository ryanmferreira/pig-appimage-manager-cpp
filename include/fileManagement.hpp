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
	fs::path saveLocation = fs::path(home) / defaultLocation;

	fs::path outputDirectoryPath = saveLocation;

	FileResult createFolder(fs::path& filePath);

	FileResult copyFile(fs::path& sourcePath);
	FileResult giveExecPermissions(fs::path& filePath);

	FileResult createAppSandboxFolder(fs::path& filePath, std::string folderName);
	FileResult removeAppSandboxFolder(fs::path& filePath, std::string folderName);

	FileResult launchApp(fs::path& filePath);

	FileResult deleteFileOrFolder(fs::path& filePath);
	FileResult destroyApp(fs::path& filePath);
};