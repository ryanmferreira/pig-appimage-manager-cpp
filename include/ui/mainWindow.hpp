#pragma once

#include "fileManagement.hpp"
#include "scanApps.hpp"

#include <gtkmm.h>

extern FileManagement fm;

class MainWindow : public Gtk::Window {
  public:
	MainWindow();

	Gtk::Widget* loadApps();
	Gtk::Stack stack;
	Gtk::ListBox appNavigationList;
	Gtk::ListBox* appList = nullptr;
	Gtk::Label* stats = nullptr;

	static int initializeWindow(int argc, char* argv[]);

	void addAppRow(const AppImageApp& app);
	void updateAppList();

	void showAboutDialog();
	void showAddDialog();
	void confirmUninstall(const fs::path& appPath);
	void showMessage(const std::string& text);

	void toggleSandboxFolder(const fs::path& appPath, const std::string& kind);
};