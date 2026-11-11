#include <filesystem>
#include <iostream>

#include "fileManagement.hpp"

void showPermissions(std::filesystem::perms permission) {
  using std::filesystem::perms;
  auto show = [=](char op, perms perm) {
    std::cout << (perms::none == (perm & permission) ? '-' : op);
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
  std::cout << '\n';
}

void FileManagement::createFolder(fs::path &filePath) {
  if (fs::create_directories(filePath)) {
    std::cout << "\n> Folder " << filePath << " created successfully!\n"
              << std::endl;
  } else {
    std::cout << "\n> Folder already exists or failed to create.\n "
              << std::endl;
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
      std::cout << "> Successfuly copied file " << destinationPath.filename()
                << " to " << destinationPath << std::endl;

      giveExecPermissions(destinationPath);
    }
  } catch (const fs::filesystem_error &error) {
    std::cerr << "Error copying file: maybe the file " << fileName
              << " already exists in " << saveLocation << std::endl;
  }
}

void FileManagement::giveExecPermissions(fs::path &filePath) {
  try {
    fs::permissions(filePath, fs::perms::owner_exec, fs::perm_options::add);

    std::cout << "\n> Added execution permission for the file "
              << filePath.filename() << std::endl;

    showPermissions(std::filesystem::status(filePath).permissions());

  } catch (const fs::filesystem_error &error) {
    std::cerr << "\n> Error: " << error.what() << std::endl;
  }
}

void FileManagement::openFile(fs::path &filePath) {
  std::cout << "\n> Attempting to open file " << filePath.filename() << "!"
            << std::endl;

  bool result = std::system(filePath.c_str());

  try {
    if (result == 0) {
      std::cout << "\n> File " << filePath.filename()
                << " executed successfully!" << std::endl;
    }
  } catch (int errorCode) {
    std::cerr << "\n> Error: Failed to open the file " << filePath << std::endl;
  }
}

void FileManagement::createAppHomeFolder(fs::path &filePath) {
  std::cout << "\n> Creating .home folder for " << filePath.filename()
            << std::endl;

  fs::path appHomeFolder = filePath.string() + ".home";
  createFolder(appHomeFolder);
}

void FileManagement::deleteFile(fs::path &filePath) {
  bool success = fs::exists(filePath) && fs::is_regular_file(filePath);

  try {
    if (success) {
      fs::remove(filePath);
    }
  } catch (int errorCode) {
    std::cerr << "\n> Error: File " << filePath
              << " does not exist or is not a regular file." << std::endl;
  }
}