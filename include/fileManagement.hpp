#pragma once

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
	fs::path getConfigFolderPath();
	fs::path getHomePath();

	fs::path getConfigFilePath();

	std::string getUser();

	fs::path defaultLocation = "Programs/AppImage";

	fs::path getOutputDirectoryPath();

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