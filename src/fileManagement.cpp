#include <cstdlib>
#include <filesystem>
#include <string>

#include "fileManagement.hpp"
#include "utils.hpp"

using namespace Console;

void showPermissions(std::filesystem::perms permission) {
  using std::filesystem::perms;
  auto show = [=](char op, perms perm) {
    auto result = perms::none == (perm & permission) ? '-' : op;
    Console::println(std::string(1, result));
  };

  show('r', perms::owner_read);
  show('w', perms::owner_write);
  show('x', perms::owner_exec);
  show('r', perms::group_read);
  show('w', perms::group_write);
  show('x', perms::group_exec);
  show('r', perms::others_read);
  show('w', perms::others_write);
  show('x', perms::others_exec);
  Console::println("");
}

void FileManagement::createFolder(fs::path &filePath) {
  if (fs::create_directories(filePath)) {
    Console::println("\n> Folder " + filePath.string() +
                     " created successfully!");
  } else {
    Console::println("\n> Folder already exists or failed to create.");
  }
}

void FileManagement::copyFile(fs::path &sourcePath) {
  fs::path fileFolderName = sourcePath.stem();
  fs::path fileName = sourcePath.filename();
  fs::path appFolder = saveLocation / fileFolderName;

  createFolder(appFolder);

  fs::path destinationPath = appFolder / fileName;

  try {
    bool success = fs::copy_file(sourcePath, destinationPath);

    if (success) {
      Console::println("> Successfully copied file " +
                       destinationPath.filename().string() + " to " +
                       destinationPath.string());

      giveExecPermissions(destinationPath);
    }
  } catch (const fs::filesystem_error &error) {
    if (error.code() == std::errc::file_exists) {
      Console::printError("Error: The file " + fileName.string() +
                          " already exists in " + saveLocation);
    } else {
      Console::printError("Error copying file: " + std::string(error.what()));
    }
  }
}

void FileManagement::giveExecPermissions(fs::path &filePath) {
  try {
    fs::permissions(filePath, fs::perms::owner_exec, fs::perm_options::add);

    Console::println("\n> Added execution permission for the file " +
                     filePath.filename().string());

    showPermissions(std::filesystem::status(filePath).permissions());
  } catch (const fs::filesystem_error &error) {
    Console::printError(error.what());
  }
}

void FileManagement::openFile(fs::path &filePath) {
  Console::println("\n> Attempting to open file " +
                   filePath.filename().string() + "!");

  std::filesystem::path command = "\"" + filePath.string() + "\"";
  int result = std::system(command.c_str());

  if (result == 0) {
    Console::println("\n> File " + filePath.filename().string() +
                     " executed successfully!");
  } else {
    Console::printError("Failed to open the file " + filePath.string());
  }
}

void FileManagement::createAppHomeFolder(fs::path &filePath) {
  Console::println("\n> Creating .home folder for " +
                   filePath.filename().string());

  fs::path appHomeFolder = filePath.string() + ".home";
  createFolder(appHomeFolder);
}

void FileManagement::deleteFile(fs::path &filePath) {
  try {
    if (fs::exists(filePath) && fs::is_regular_file(filePath)) {
      fs::remove(filePath);
      Console::println("\n> File " + filePath.string() +
                       " deleted successfully!");
    } else {
      Console::printWarning("File " + filePath.string() +
                            " does not exist or is not a regular file.");
    }
  } catch (const fs::filesystem_error &error) {
    Console::printError("\n> Error deleting file: " + error.code().message());
  }
}
