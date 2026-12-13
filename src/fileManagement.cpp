#include "fileManagement.hpp"

#include "utils.hpp"

#include <filesystem>
#include <giomm/init.h>
#include <giomm/subprocess.h>
#include <string>

using namespace Console;

void showPermissions(std::filesystem::perms permission) {
	using std::filesystem::perms;

	auto show = [=](char op, perms perm) {
		char result = perms::none == (perm & permission) ? '-' : op;
		Console::print(std::string(1, result));
	};

	Console::print("> (");

	show('r', perms::owner_read);
	show('w', perms::owner_write);
	show('x', perms::owner_exec);
	show('r', perms::group_read);
	show('w', perms::group_write);
	show('x', perms::group_exec);
	show('r', perms::others_read);
	show('w', perms::others_write);
	show('x', perms::others_exec);

	Console::print(")");
	Console::println("");
}

FileResult FileManagement::createFolder(const fs::path& filePath) {
	std::string message;

	try {
		bool created = fs::create_directories(filePath);

		if (created) {
			message = "Folder " + filePath.string() + " created successfully!";
			Console::printSuccess(message);

			return {true, LogLevel::Success, message};
		}
	} catch (const fs::filesystem_error& error) {
		if (error.code() == std::errc::file_exists) {
			message = "Home folder " + filePath.string() + " already exists. Skipping creation.";
			Console::printWarning(message);

			return {false, LogLevel::Warning, message};
		} else {
			message = "Error creating folder: " + error.code().message();
			Console::printError(message);

			return {false, LogLevel::Error, message};
		}
	}

	return {};
}

FileResult FileManagement::copyFile(const fs::path& sourcePath) {
	std::string message;

	fs::path fileFolderName = sourcePath.stem();
	fs::path appFolder = outputDirectoryPath / fileFolderName;

	fs::path fileName = sourcePath.filename();

	fs::path destinationPath = appFolder / fileName;

	try {
		FileResult result = createFolder(appFolder);

		if (result.level == LogLevel::Error) {
			return result;
		}

		if (fs::exists(destinationPath)) {
			message = "File " + fileName.string() + " already exists in " + outputDirectoryPath.string() + ". Replacing it.";
			Console::printWarning(message);
		}

		bool copied = fs::copy_file(sourcePath, destinationPath, fs::copy_options::overwrite_existing);

		if (copied) {
			message = "Copied file " + destinationPath.filename().string() + " to " + destinationPath.string();
			Console::printSuccess(message);

			FileResult execResult = giveExecPermissions(destinationPath);

			if (!execResult.ok) {
				return execResult;
			}

			return {true, LogLevel::Success, message};
		}
	} catch (const fs::filesystem_error& error) {
		message = "Error copying file: " + error.code().message();
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	return {};
}

FileResult FileManagement::giveExecPermissions(const fs::path& filePath) {
	std::string message;

	try {
		fs::permissions(filePath, fs::perms::owner_exec, fs::perm_options::add);

		message = "Execution permission added successfully for the file " + filePath.filename().string();
		Console::printSuccess(message);

		showPermissions(std::filesystem::status(filePath).permissions());

		return {true, LogLevel::Success, message};
	} catch (const fs::filesystem_error& error) {
		message = "Error giving execution permission: " + error.code().message();
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	return {};
}

FileResult FileManagement::launchApp(const fs::path& filePath) {
	Console::printInfo("Attempting to open file " + filePath.filename().string() + "!");
	std::string message;

	try {
		Gio::init();
		Gio::Subprocess::create({filePath});

		message = "Opening file " + filePath.filename().string() + "...";
		Console::printSuccess(message);

		return {true, LogLevel::Success, message};
	} catch (const Glib::Error& error) {
		message = "Failed to open the file " + filePath.filename().string() + ": " + error.what();
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	return {};
}

FileResult FileManagement::createAppSandboxFolder(const fs::path& filePath, const std::string& folderName) {
	Console::printInfo("Creating ." + folderName + " folder for " + filePath.filename().string());
	std::string message;

	try {
		fs::path appHomeFolder = filePath.string() + "." + folderName;

		if (!fs::exists(appHomeFolder)) {
			FileResult execResult = createFolder(appHomeFolder);
			message = execResult.message;

			if (!execResult.ok) {
				return {false, LogLevel::Warning, message};
			}

			message = "Created ." + folderName + " folder for " + filePath.filename().string();
			Console::printSuccess(message);
		} else {
			message = "The ." + folderName + " folder for " + filePath.filename().string() + " already exists.";
			Console::printWarning(message);
		}

		return {true, LogLevel::Success, message};
	} catch (const fs::filesystem_error& error) {
		message = "Error creating ." + folderName + " folder: " + error.code().message();
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	return {};
}
FileResult FileManagement::removeAppSandboxFolder(const fs::path& filePath, const std::string& folderName) {
	Console::printInfo("Removing ." + folderName + " folder for " + filePath.filename().string());
	std::string message;

	try {
		fs::path appHomeFolder = filePath.string() + "." + folderName;

		FileResult result = deleteFileOrFolder(appHomeFolder);

		if (result.ok) {
			message = "Removed ." + folderName + " folder for " + filePath.filename().string();
			Console::printSuccess(message);

			return {true, LogLevel::Success, message};
		}
	} catch (const fs::filesystem_error& error) {
		message = "Error removing ." + folderName + " folder: " + error.code().message();
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	return {};
}
FileResult FileManagement::searchAppSandboxFolder(const fs::path& filePath, const std::string& folderName) {
	Console::printInfo("Searching for ." + folderName + " folder for " + filePath.filename().string());
	std::string message;

	try {
		fs::path appHomeFolder = filePath.string() + "." + folderName;

		if (fs::exists(appHomeFolder)) {
			message = "Found ." + folderName + " folder for " + filePath.filename().string();
			Console::printSuccess(message);

			return {true, LogLevel::Success, message};
		} else {
			message = "The ." + folderName + " folder for " + filePath.filename().string() + " does not exist.";
			Console::printWarning(message);

			return {false, LogLevel::Warning, message};
		}
	} catch (const fs::filesystem_error& error) {
		message = "Error searching for ." + folderName + " folder: " + error.code().message();
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	return {};
}
FileResult FileManagement::deleteFileOrFolder(const fs::path& filePath) {
	std::string message;

	try {
		if (fs::exists(filePath)) {
			uintmax_t deleted = fs::remove_all(filePath);

			if (deleted) {
				message = "Deleted file " + filePath.string() + "!";
				Console::printSuccess(message);

				return {true, LogLevel::Success, message};
			}
		} else {
			message = "File " + filePath.string() + " does not exist.";
			Console::printWarning(message);

			return {false, LogLevel::Warning, message};
		}
	} catch (const fs::filesystem_error& error) {
		message = "Error deleting file: " + error.code().message();
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	return {};
}

FileResult FileManagement::destroyApp(const fs::path& filePath) {
	std::string message;

	fs::path appFolder = filePath.parent_path();
	fs::path storage = appFolder.parent_path();

	if (appFolder == outputDirectoryPath || storage != outputDirectoryPath) {
		message = "File " + filePath.string() + " is not located in the default folder. Cannot uninstall.";
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	if (Utils::toLower(filePath.extension()) != ".appimage") {
		message = "File " + filePath.string() + " is not a valid AppImage.";
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	try {
		if (fs::exists(filePath)) {
			uintmax_t deleted = fs::remove_all(filePath.parent_path());

			if (deleted) {
				message = "Deleted app " + filePath.string() + "!";
				Console::printSuccess(message);

				return {true, LogLevel::Success, message};
			}
		} else {
			message = "File " + filePath.string() + " does not exist.";
			Console::printWarning(message);

			return {false, LogLevel::Warning, message};
		}
	} catch (const fs::filesystem_error& error) {
		message = "Error deleting app: " + error.code().message();
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	return {};
}