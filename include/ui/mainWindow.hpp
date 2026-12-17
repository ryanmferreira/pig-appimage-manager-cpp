#pragma once

#include "fileManagement.hpp"
#include "scanApps.hpp"

#include <gtkmm.h>

extern FileManagement fileManager;

class MainWindow : public Gtk::Window {
  public:
	MainWindow();

	Gtk::Widget* createApplicationsPage();
	Gtk::Widget* createSettingsPage();

	Gtk::Stack stack;
	Gtk::ListBox navigationList;
	Gtk::ListBox* appListBox = nullptr;
	Gtk::Label* appCountLabel = nullptr;

	static int launchMainWindow(int argc, char* argv[]);

	void createAppListItem(const AppImageInfo& app);
	void reloadAppList();

	void showAboutDialog();
	void showAddDialog();
	void confirmUninstall(const fs::path& appPath);
	void showMessage(const std::string& text);

	void toggleSandboxFolder(const fs::path& appPath, const std::string& folderName);
};