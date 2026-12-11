#include <filesystem>
#include <string>
#include <vector>

#include "fileManagement.hpp"
#include "scanApps.hpp"
#include "utils.hpp"

using namespace Console;

extern FileManagement fm;

std::vector<AppImageApp> scanInstalledApps(fs::path defaultFolder) {
  std::vector<AppImageApp> installedApps;

  Console::printInfo("Scanning " + defaultFolder.string() + " folder...");

  if (!fs::exists(defaultFolder)) {
    printError("No default folder detected. Aborting program");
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

  Console::println("\n> Installed AppImage apps:");

  if (installedApps.empty()) {
    Console::printInfo("No AppImage apps found in the default folder.");
    return;
  }

  for (const auto &app : installedApps) {
    Console::println(" - " + app.name + " (" + app.binaryPath.string() + ")");
  }
}