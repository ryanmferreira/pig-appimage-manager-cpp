#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#include "fileManagement.hpp"
#include "scanApps.hpp"

extern FileManagement fm;

std::vector<AppImageApp> scanInstalledApps(fs::path defaultFolder) {
  std::vector<AppImageApp> installedApps;

  std::cout << "> Scanning " + defaultFolder.string() + " folder..."
            << std::endl;

  if (!fs::exists(defaultFolder)) {
    std::cerr << "> No default folder detected. Aborting program" << std::endl;
    return installedApps;
  }

  for (const auto &entry : fs::directory_iterator(defaultFolder)) {
    if (entry.is_directory()) {
      fs::path subFolder = entry.path();
      std::string appName = subFolder.filename().string();

      fs::path expectedBinary;

      for (const auto &file : fs::directory_iterator(subFolder)) {
        if (file.path().extension() == ".appimage" ||
            file.path().extension() == ".AppImage" ||
            file.path().extension() == ".APPIMAGE") {
          expectedBinary = file.path();
          break;
        }
      }

      if (!expectedBinary.empty()) {
        AppImageApp app;
        app.name = appName;
        app.binaryPath = expectedBinary;
        installedApps.push_back(app);
      }
    }
  }

  return installedApps;
}

void loadInstalledApps() {
  std::vector<AppImageApp> installedApps = scanInstalledApps(fm.saveLocation);

  std::cout << "\n> Installed AppImage apps:" << std::endl;

  if (installedApps.empty()) {
    std::cout << "> No AppImage apps found in the default folder." << std::endl;
    return;
  }

  for (const auto &app : installedApps) {
    std::cout << " - " << app.name << " (" << app.binaryPath << ")"
              << std::endl;
  }
}