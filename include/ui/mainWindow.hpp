#pragma once

#include "scanApps.hpp"

#include <gtkmm.h>

class MainWindow : public Gtk::Window {
  public:
	MainWindow();

	Gtk::Widget* loadApps();
	Gtk::Stack m_stack;
	Gtk::ListBox* m_app_list = nullptr;
	Gtk::Label* stats = nullptr;

	static int initializeWindow(int argc, char* argv[]);

	void updateAppList();
	void addAppRow(const std::string& appName, const std::string& appPath);
	void showAddDialog();

	std::vector<AppImageApp> getInstalledApps();
};