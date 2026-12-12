#include "fileManagement.hpp"

#include "utils.hpp"

#include <filesystem>
#include <giomm/subprocess.h>

using namespace Console;

void showPermissions(std::filesystem::perms permission) {
	using std::filesystem::perms;
	auto show = [=](char op, perms perm) {
		auto result = perms::none == (perm & permission) ? '-' : op;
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

FileResult FileManagement::createFolder(fs::path& filePath) {
	try {
		bool created = fs::create_directories(filePath);

		if (created) {
			std::string message = "Folder " + filePath.string() + " created successfully!";
			Console::printSuccess(message);

			return {true, LogLevel::Success, message};
		}
	} catch (const fs::filesystem_error& error) {
		if (error.code() == std::errc::file_exists) {
			std::string message = "Home folder " + filePath.string() + " already exists. Skipping creation.";
			Console::printWarning(message);

			return {false, LogLevel::Warning, message};
		} else {
			std::string message = "Error creating folder: " + error.code().message();
			Console::printError(message);

			return {false, LogLevel::Error, message};
		}
	}

	return {};
}

FileResult FileManagement::copyFile(fs::path& sourcePath) {
	fs::path fileFolderName = sourcePath.stem();
	fs::path fileName = sourcePath.filename();
	fs::path appFolder = saveLocation / fileFolderName;

	FileResult result = createFolder(appFolder);

	if (!result.ok) {
		return result;
	}

	fs::path destinationPath = appFolder / fileName;

	try {
		bool copied = fs::copy_file(sourcePath, destinationPath);

		if (copied) {
			std::string message = "Copied file " + destinationPath.filename().string() + " to " + destinationPath.string();
			Console::printSuccess(message);

			FileResult execResult = giveExecPermissions(destinationPath);

			if (!execResult.ok) {
				return execResult;
			}

			return {true, LogLevel::Success, message};
		}
	} catch (const fs::filesystem_error& error) {
		if (error.code() == std::errc::file_exists) {
			std::string message = "File " + fileName.string() + " already exists in " + saveLocation.string() + ". Skipping copy.";
			Console::printWarning(message);

			return {false, LogLevel::Warning, message};
		} else {
			std::string message = "Error copying file: " + error.code().message();
			Console::printError(message);

			return {false, LogLevel::Error, message};
		}
	}

	return {};
}

FileResult FileManagement::giveExecPermissions(fs::path& filePath) {
	try {
		fs::permissions(filePath, fs::perms::owner_exec, fs::perm_options::add);

		std::string message = "Execution permission added successfully for the file " + filePath.filename().string();
		Console::printSuccess(message);

		showPermissions(std::filesystem::status(filePath).permissions());

		return {true, LogLevel::Success, message};
	} catch (const fs::filesystem_error& error) {
		std::string message = "Error giving execution permission: " + error.code().message();
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	return {};
}

FileResult FileManagement::openFile(fs::path& filePath) {
	Console::printInfo("Attempting to open file " + filePath.filename().string() + "!");

	try {
		Gio::Subprocess::create({filePath});

		std::string message = "Opening file " + filePath.filename().string() + "...";
		Console::printSuccess(message);

		return {true, LogLevel::Success, message};
	} catch (const Glib::Error& error) {
		std::string message = "Failed to open the file " + filePath.filename().string() + ": " + error.what();
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	return {};
}

FileResult FileManagement::createAppHomeFolder(fs::path& filePath) {
	Console::printInfo("Creating .home folder for " + filePath.filename().string());

	try {
		fs::path appHomeFolder = filePath.string() + ".home";
		auto execResult = createFolder(appHomeFolder);

		std::string message = execResult.message;

		if (!fs::exists(appHomeFolder)) {
			message = "Created .home folder for " + filePath.filename().string();
			Console::printSuccess(message);
		} else {
			message = "The .home folder for " + filePath.filename().string() + " already exists.";
			Console::printWarning(message);
		}

		if (!execResult.ok) {
			return {false, LogLevel::Warning, message};
		}

		return {true, LogLevel::Success, message};
	} catch (const fs::filesystem_error& error) {
		std::string message = "Error creating .home folder: " + error.code().message();
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	return {};
}

FileResult FileManagement::deleteFile(fs::path& filePath) {
	try {
		if (fs::exists(filePath)) {
			auto deleted = fs::remove(filePath);

			if (deleted) {
				std::string message = "Deleted file " + filePath.string() + "!";
				Console::printSuccess(message);

				return {true, LogLevel::Success, message};
			}
		} else {
			std::string message = "File " + filePath.string() + " does not exist.";
			Console::printWarning(message);

			return {false, LogLevel::Warning, message};
		}
	} catch (const fs::filesystem_error& error) {
		std::string message = "Error deleting file: " + error.code().message();
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	return {};
}

FileResult FileManagement::deleteApp(fs::path& filePath) {
	try {
		if (fs::exists(filePath)) {
			auto deleted = fs::remove_all(filePath.parent_path());

			if (deleted) {
				std::string message = "Deleted app " + filePath.string() + "!";
				Console::printSuccess(message);

				return {true, LogLevel::Success, message};
			}
		} else {
			std::string message = "File " + filePath.string() + " does not exist.";
			Console::printWarning(message);

			return {false, LogLevel::Warning, message};
		}
	} catch (const fs::filesystem_error& error) {
		std::string message = "Error deleting app: " + error.code().message();
		Console::printError(message);

		return {false, LogLevel::Error, message};
	}

	return {};
}