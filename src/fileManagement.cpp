#include "fileManagement.hpp"

#include "utils.hpp"

#include <cstdlib>
#include <filesystem>
#include <string>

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

void FileManagement::createFolder(fs::path& filePath) {
	try {
		bool sucess = fs::create_directories(filePath);

		if (sucess) {
			Console::printSuccess("Folder " + filePath.string() + " created successfully!");
		}
	} catch (const fs::filesystem_error& error) {
		if (error.code() == std::errc::file_exists) {
			Console::printWarning("Home folder " + filePath.string() + " already exists. Skipping creation.");
		} else {
			Console::printError("Error creating folder: " + error.code().message());
		}
	}
}

void FileManagement::copyFile(fs::path& sourcePath) {
	fs::path fileFolderName = sourcePath.stem();
	fs::path fileName = sourcePath.filename();
	fs::path appFolder = saveLocation / fileFolderName;

	createFolder(appFolder);

	fs::path destinationPath = appFolder / fileName;

	try {
		bool success = fs::copy_file(sourcePath, destinationPath);

		if (success) {
			Console::printSuccess("Copied file " + destinationPath.filename().string() + " to " + destinationPath.string());

			giveExecPermissions(destinationPath);
		}
	} catch (const fs::filesystem_error& error) {
		if (error.code() == std::errc::file_exists) {
			Console::printError("File " + fileName.string() + " already exists in " + saveLocation + ". Skipping copy.");
		} else {
			Console::printError("Error copying file: " + error.code().message());
		}
	}
}

void FileManagement::giveExecPermissions(fs::path& filePath) {
	try {
		fs::permissions(filePath, fs::perms::owner_exec, fs::perm_options::add);

		Console::printSuccess("Added execution permission for the file " + filePath.filename().string());

		showPermissions(std::filesystem::status(filePath).permissions());
	} catch (const fs::filesystem_error& error) {
		Console::printError(error.what());
	}
}

void FileManagement::openFile(fs::path& filePath) {
	Console::printInfo("Attempting to open file " + filePath.filename().string() + "!");

	int result = std::system(filePath.string().c_str());

	if (result == 0) {
		Console::printSuccess("Executed " + filePath.filename().string() + "!");
	} else {
		Console::printError("Failed to open the file " + filePath.string());
	}
}

void FileManagement::createAppHomeFolder(fs::path& filePath) {
	Console::printInfo("Creating .home folder for " + filePath.filename().string());

	fs::path appHomeFolder = filePath.string() + ".home";

	createFolder(appHomeFolder);
}

void FileManagement::deleteFile(fs::path& filePath) {
	try {
		if (fs::exists(filePath)) {
			fs::remove(filePath);
			Console::printSuccess("Deleted file " + filePath.string() + "!");
		} else {
			Console::printWarning("File " + filePath.string() + " does not exist.");
		}
	} catch (const fs::filesystem_error& error) {
		Console::printError("Error deleting file: " + error.code().message());
	}
}

void FileManagement::deleteApp(fs::path& filePath) {
	try {
		if (fs::exists(filePath)) {
			fs::remove_all(filePath.parent_path());
			Console::printSuccess("Deleted app " + filePath.string() + "!");
		} else {
			Console::printWarning("File " + filePath.string() + " does not exist.");
		}
	} catch (const fs::filesystem_error& error) {
		Console::printError("Error deleting file: " + error.code().message());
	}
}