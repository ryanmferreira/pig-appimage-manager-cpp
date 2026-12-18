#include "ui/mainWindow.hpp"

#include "scanApps.hpp"
#include "utils.hpp"

#include <giomm/asyncresult.h>
#include <glibconfig.h>
#include <glibmm/refptr.h>
#include <gtkmm/enums.h>
#include <gtkmm/listboxrow.h>
#include <gtkmm/object.h>
#include <gtkmm/separator.h>
#include <string>
#include <vector>

namespace {
Gtk::Button* createMenuItemButton() {
	auto* button = Gtk::make_managed<Gtk::Button>();
	button->set_hexpand(true);
	button->add_css_class("flat");

	return button;
}

Gtk::Box* createIconButtonBox(std::string iconName, std::string text) {
	auto* box = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL, 6);

	auto* icon = Gtk::make_managed<Gtk::Image>();
	icon->set_from_icon_name(iconName);

	auto* label = Gtk::make_managed<Gtk::Label>(text);

	box->append(*icon);
	box->append(*label);

	return box;
}

Gtk::ListBoxRow* createNavigationRow(std::string iconName, std::string text) {
	auto* navigationRow = Gtk::make_managed<Gtk::ListBoxRow>();
	auto* itemBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL);
	itemBox->set_spacing(12);

	auto* itemIcon = Gtk::make_managed<Gtk::Image>();
	itemIcon->set_from_icon_name(iconName);

	auto* itemLabel = Gtk::make_managed<Gtk::Label>(text);

	itemBox->append(*itemIcon);
	itemBox->append(*itemLabel);

	navigationRow->set_child(*itemBox);

	return navigationRow;
}

Gtk::Separator* createHorizontalSeparator() {
	auto* separator = Gtk::make_managed<Gtk::Separator>(Gtk::Orientation::HORIZONTAL);

	return separator;
}
} // namespace

int MainWindow::launchMainWindow(int argc, char* argv[]) {
	auto app = Gtk::Application::create("com.ryanf.pig");

	return app->make_window_and_run<MainWindow>(argc, argv);
}

// App identity (brand) at the top of the sidebar
Gtk::Box* createBrandBox() {
	auto* brandBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 12);
	brandBox->set_margin_top(16);
	brandBox->set_margin_start(16);
	brandBox->set_margin_end(16);

	auto* brandTitleLabel = Gtk::make_managed<Gtk::Label>("PIG");
	brandTitleLabel->add_css_class("title-2");
	brandTitleLabel->set_xalign(0);

	auto* brandSubtitleLabel = Gtk::make_managed<Gtk::Label>("AppImage Manager");
	brandSubtitleLabel->add_css_class("dim-label");
	brandSubtitleLabel->add_css_class("caption");
	brandSubtitleLabel->set_xalign(0);

	brandBox->append(*brandTitleLabel);
	brandBox->append(*brandSubtitleLabel);
	brandBox->append(*createHorizontalSeparator());

	return brandBox;
}

MainWindow::MainWindow() {
	// ---- Window ----
	set_title("PIG ~ AppImage Manager ~ " + Utils::greeting());
	set_default_size(880, 560);

	// ---- CSS ----
	auto css = Gtk::CssProvider::create();

	css->load_from_data(R"(
    headerbar {
        background: transparent;
        border: none;
        box-shadow: none;
    }

    .sidebar-card {
        background-color: @sidebar_bg_color;
        border-radius: 12px;
    }

    .navigation-sidebar         { background: transparent; }
    .navigation-sidebar row     { border-radius: 12px; }

    .app-card,
    .app-card row,
	.app-card viewport          { border-radius: 12px; }

    .app-list {
        background-color: @theme_base_color;
    }
	)");

	Gtk::StyleProvider::add_provider_for_display(Gdk::Display::get_default(), css, GTK_STYLE_PROVIDER_PRIORITY_USER);

	// ---- Header Bar ----
	auto* headerBar = Gtk::make_managed<Gtk::HeaderBar>();

	headerBar->set_show_title_buttons(true);

	// ---- Menu Button ----
	auto* menuButton = Gtk::make_managed<Gtk::MenuButton>();
	menuButton->set_icon_name("open-menu-symbolic");
	menuButton->add_css_class("flat");
	menuButton->set_tooltip_text("Menu");

	auto* menuPopover = Gtk::make_managed<Gtk::Popover>();
	menuPopover->add_css_class("menu");

	auto* menuPopoverBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 2);
	menuPopoverBox->set_margin(8);

	auto* aboutButton = Gtk::make_managed<Gtk::Button>("About");
	aboutButton->add_css_class("flat");

	aboutButton->signal_clicked().connect([this, menuPopover]() {
		showAboutDialog();
		menuPopover->popdown();
	});

	menuPopoverBox->append(*aboutButton);
	menuPopover->set_child(*menuPopoverBox);

	menuButton->set_popover(*menuPopover);

	headerBar->pack_start(*menuButton);

	set_titlebar(*headerBar);

	// ---- Sidebar ----
	navigationList.add_css_class("navigation-sidebar");
	navigationList.set_selection_mode(Gtk::SelectionMode::SINGLE);
	navigationList.set_size_request(192, -1);
	navigationList.set_margin_start(8);
	navigationList.set_margin_end(8);

	stack.add(*createApplicationsPage(), "apps");

	auto* sidebarBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 12);
	sidebarBox->add_css_class("sidebar-card");
	sidebarBox->set_margin(16);
	sidebarBox->set_margin_end(0);

	auto* appsNavRow = createNavigationRow("application-x-executable-symbolic", "Applications");
	auto* settingsNavRow = createNavigationRow("preferences-system-symbolic", "Settings");

	navigationList.append(*appsNavRow);
	navigationList.append(*settingsNavRow);

	navigationList.select_row(*appsNavRow);

	sidebarBox->append(*createBrandBox());
	sidebarBox->append(navigationList);

	// ---- Layout ----
	auto* contentBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL);
	contentBox->set_hexpand(true);
	contentBox->set_vexpand(true);
	contentBox->append(stack);

	auto* bodyBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL);
	bodyBox->set_hexpand(true);
	bodyBox->set_vexpand(true);
	bodyBox->append(*sidebarBox);
	bodyBox->append(*contentBox);

	auto* rootBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL);
	rootBox->set_expand(true);
	rootBox->append(*bodyBox);

	set_child(*rootBox);
}

Gtk::Widget* MainWindow::createApplicationsPage() {
	auto* applicationsPageBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 12);
	applicationsPageBox->set_margin(16);

	auto* toolbarBox = Gtk::make_managed<Gtk::Box>();
	toolbarBox->set_orientation(Gtk::Orientation::HORIZONTAL);
	toolbarBox->set_hexpand(true);
	toolbarBox->set_spacing(12);
	toolbarBox->set_valign(Gtk::Align::CENTER);

	auto* addButton = Gtk::make_managed<Gtk::Button>();
	addButton->set_icon_name("list-add-symbolic");
	addButton->add_css_class("suggested-action");
	addButton->set_tooltip_text("Add an AppImage file to the default folder");
	addButton->set_halign(Gtk::Align::START);
	addButton->set_valign(Gtk::Align::CENTER);

	auto* refreshButton = Gtk::make_managed<Gtk::Button>();
	refreshButton->set_icon_name("view-refresh-symbolic");
	refreshButton->set_tooltip_text("Refresh the list of installed AppImages");
	refreshButton->set_halign(Gtk::Align::START);
	refreshButton->set_valign(Gtk::Align::CENTER);

	addButton->signal_clicked().connect([this]() {
		showAddDialog();
	});

	refreshButton->signal_clicked().connect([this]() {
		reloadAppList();
	});

	appListBox = Gtk::make_managed<Gtk::ListBox>();
	appListBox->add_css_class("app-list");
	appListBox->set_expand(true);

	appCountLabel = Gtk::make_managed<Gtk::Label>();
	appCountLabel->add_css_class("dim-label");
	appCountLabel->add_css_class("caption");
	appCountLabel->set_xalign(0);

	auto* applicationsTitleLabel = Gtk::make_managed<Gtk::Label>("Applications");
	applicationsTitleLabel->add_css_class("title-1");
	applicationsTitleLabel->set_xalign(0);

	auto* appSearchInput = Gtk::make_managed<Gtk::SearchEntry>();
	appSearchInput->set_placeholder_text("Search applications...");
	appSearchInput->set_size_request(320, -1);
	appSearchInput->set_hexpand(true);
	appSearchInput->set_tooltip_text("Search installed applications");

	toolbarBox->append(*appSearchInput);
	toolbarBox->append(*refreshButton);
	toolbarBox->append(*addButton);

	auto* appListScroll = Gtk::make_managed<Gtk::ScrolledWindow>();
	appListScroll->set_child(*appListBox);
	appListScroll->add_css_class("app-card");
	appListScroll->set_expand(true);

	auto* applicationsHeaderBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 12);
	applicationsHeaderBox->set_hexpand(true);
	applicationsHeaderBox->append(*applicationsTitleLabel);
	applicationsHeaderBox->append(*appCountLabel);

	applicationsPageBox->append(*applicationsHeaderBox);
	applicationsPageBox->append(*toolbarBox);
	applicationsPageBox->append(*appListScroll);

	reloadAppList();

	return applicationsPageBox;
}

void MainWindow::reloadAppList() {
	appListBox->remove_all();

	std::vector<AppImageInfo> installedApps = discoverInstalledApps(fileManager.getOutputDirectoryPath());

	std::string text = std::to_string(installedApps.size()) + " apps installed";

	appCountLabel->set_text(text);
	appCountLabel->add_css_class("dim-label");
	appCountLabel->set_halign(Gtk::Align::START);

	for (const AppImageInfo& app : installedApps) {
		createAppListItem(app);
	}
}

void MainWindow::createAppListItem(const AppImageInfo& app) {
	/* Expected layout:
	  +--------------------------+
	  | [icon] App Name                                 < :  |
	  | /path/to/app                                         |
	  +--------------------------+
	*/

	auto* appRow = Gtk::make_managed<Gtk::ListBoxRow>();

	auto* rowBox = Gtk::make_managed<Gtk::Box>();
	rowBox->set_orientation(Gtk::Orientation::HORIZONTAL);
	rowBox->set_spacing(12);
	rowBox->set_margin(16);

	// Create a vertical box to hold the app and path labels
	auto* appDetailsBox = Gtk::make_managed<Gtk::Box>();
	appDetailsBox->set_hexpand(true);
	appDetailsBox->set_orientation(Gtk::Orientation::VERTICAL);
	appDetailsBox->set_halign(Gtk::Align::FILL);
	appDetailsBox->set_valign(Gtk::Align::CENTER);
	appDetailsBox->set_spacing(2);

	// Create a horizontal box to hold the icon and app name
	auto* appNameBox = Gtk::make_managed<Gtk::Box>();
	appNameBox->set_orientation(Gtk::Orientation::HORIZONTAL);
	appNameBox->set_spacing(12);

	auto* appIcon = Gtk::make_managed<Gtk::Image>();
	appIcon->set_from_icon_name("application-x-executable-symbolic");
	appIcon->set_pixel_size(32);

	auto* appNameLabel = Gtk::make_managed<Gtk::Label>(app.appName);
	appNameLabel->add_css_class("heading");
	appNameLabel->set_xalign(0);
	appNameLabel->set_ellipsize(Pango::EllipsizeMode::END);

	auto* appPathLabel = Gtk::make_managed<Gtk::Label>(app.appPath.string());

	appPathLabel->set_ellipsize(Pango::EllipsizeMode::START);
	appPathLabel->set_xalign(0);
	appPathLabel->add_css_class("dim-label");

	// Create a "launch" button for the app

	auto* launchButton = Gtk::make_managed<Gtk::Button>();
	launchButton->set_icon_name("media-playback-start-symbolic");
	launchButton->add_css_class("flat");
	launchButton->set_tooltip_text("Launch " + app.appName);

	launchButton->signal_clicked().connect([this, app]() {
		fs::path filePath = app.appPath;
		FileResult result = fileManager.launchApp(filePath);

		if (!result.ok) {
			showMessage(result.message);
		}
	});

	// Create a "more" button with a popover menu for additional actions

	auto* moreButton = Gtk::make_managed<Gtk::MenuButton>();
	moreButton->set_icon_name("view-more-symbolic");
	moreButton->add_css_class("flat");
	moreButton->set_tooltip_text("More options for " + app.appName);

	// Create a popover menu for the "more" button

	auto* appActionsPopover = Gtk::make_managed<Gtk::Popover>();
	appActionsPopover->add_css_class("menu");

	auto* appActionMenuLayout = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 2);
	appActionMenuLayout->set_margin(8);

	auto* purgeAppButton = createMenuItemButton();
	purgeAppButton->set_child(*createIconButtonBox("edit-delete-symbolic", "Purge app"));
	purgeAppButton->add_css_class("destructive-action");

	auto* openInFolderButton = createMenuItemButton();
	openInFolderButton->set_child(*createIconButtonBox("folder-open-symbolic", "Open in file manager"));

	auto* createHomeButton = createMenuItemButton();
	createHomeButton->set_child(app.hasHomeFolder ? *createIconButtonBox("user-trash-symbolic", "Delete .home folder") : *createIconButtonBox("user-home-symbolic", "Create .home folder"));

	auto* createConfigButton = createMenuItemButton();
	createConfigButton->set_child(app.hasConfigFolder ? *createIconButtonBox("user-trash-symbolic", "Delete .config folder") : *createIconButtonBox("settings-symbolic", "Create .config folder"));

	purgeAppButton->signal_clicked().connect([this, appActionsPopover, app]() {
		fs::path filePath = app.appPath;
		appActionsPopover->popdown();
		confirmUninstall(filePath);
	});

	createHomeButton->signal_clicked().connect([this, appActionsPopover, app]() {
		fs::path filePath = app.appPath;
		appActionsPopover->popdown();
		toggleSandboxFolder(filePath, "home");
	});

	createConfigButton->signal_clicked().connect([this, appActionsPopover, app]() {
		fs::path filePath = app.appPath;
		appActionsPopover->popdown();
		toggleSandboxFolder(filePath, "config");
	});

	openInFolderButton->signal_clicked().connect([appActionsPopover, app]() {
		fs::path filePath = app.appPath;
		appActionsPopover->popdown();
		fileManager.openAppFolder(filePath);
	});

	appActionMenuLayout->append(*purgeAppButton);

	appActionMenuLayout->append(*createHorizontalSeparator());

	appActionMenuLayout->append(*openInFolderButton);

	appActionMenuLayout->append(*createHorizontalSeparator());

	appActionMenuLayout->append(*createHomeButton);
	appActionMenuLayout->append(*createConfigButton);

	appActionsPopover->set_child(*appActionMenuLayout);
	moreButton->set_popover(*appActionsPopover);

	// Group the row actions so they stay vertically centered
	auto* rowActionsBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL, 4);
	rowActionsBox->set_valign(Gtk::Align::CENTER);
	rowActionsBox->append(*launchButton);
	rowActionsBox->append(*moreButton);

	// Add widgets to the row

	appNameBox->append(*appIcon);
	appNameBox->append(*appNameLabel);

	appDetailsBox->append(*appNameBox);
	appDetailsBox->append(*appPathLabel);

	appDetailsBox->set_tooltip_text(app.appPath.string());

	rowBox->append(*appDetailsBox);
	rowBox->append(*rowActionsBox);

	appRow->set_child(*rowBox);

	appListBox->append(*appRow);
}

Gtk::Widget* MainWindow::createSettingsPage() {
	return Gtk::make_managed<Gtk::Label>("Settings page (coming soon)");
}

void MainWindow::showAddDialog() {
	auto dialog = Gtk::FileDialog::create();
	dialog->set_title("Select an AppImage file to add");

	auto filters = Gio::ListStore<Gtk::FileFilter>::create();

	auto appImageFilter = Gtk::FileFilter::create();
	appImageFilter->set_name("AppImage files");

	std::vector<std::string> patterns = {"*.AppImage", "*.appimage", "*.Appimage", "*.appImage", "*.APPIMAGE"};

	for (const std::string& pattern : patterns) {
		appImageFilter->add_pattern(pattern);
	}

	filters->append(appImageFilter);

	dialog->set_filters(filters);
	dialog->set_default_filter(appImageFilter);

	dialog->open(*this, [this, dialog](const Glib::RefPtr<Gio::AsyncResult>& result) {
		try {
			auto file = dialog->open_finish(result);
			fs::path sourcePath = file->get_path();

			FileResult fileResult = fileManager.copyFile(sourcePath);

			reloadAppList();
		} catch (const Gtk::DialogError& error) {
			// TODO: Handle dialog error
		} catch (const Glib::Error& error) {
			// TODO: Handle Glib error
		}
	});
}

void MainWindow::toggleSandboxFolder(const fs::path& appPath, const std::string& folderName) {
	bool exists = fileManager.checkAppSandboxFolderExists(appPath, folderName).ok;
	FileResult result = exists ? fileManager.removeAppSandboxFolder(appPath, folderName) : fileManager.createAppSandboxFolder(appPath, folderName);

	showMessage(result.message);

	reloadAppList();
}

void MainWindow::confirmUninstall(const fs::path& appPath) {
	auto dialog = Gtk::AlertDialog::create("Are you sure you want to uninstall " + appPath.filename().string() + "?");
	dialog->set_modal(true);
	dialog->set_buttons({"Cancel", "Uninstall"});
	dialog->set_cancel_button(0);
	dialog->set_default_button(0);

	dialog->choose(*this, [this, dialog, appPath](Glib::RefPtr<Gio::AsyncResult>& result) {
		try {
			if (dialog->choose_finish(result) != 1) {
				return;
			}

			fs::path filePath = appPath;

			FileResult fileResult = fileManager.purgeApp(filePath);

			if (fileResult.ok) {
				reloadAppList();
			}

			showMessage(fileResult.message);
		} catch (const Glib::Error&) {
			// TODO: User closed the dialog or an error occurred
		}
	});
}

void MainWindow::showMessage(const std::string& text) {
	auto dialog = Gtk::AlertDialog::create(text);
	dialog->set_modal(true);
	dialog->show(*this);
}

void MainWindow::showAboutDialog() {
	auto* aboutDialog = Gtk::make_managed<Gtk::AboutDialog>();
	aboutDialog->set_modal(true);
	aboutDialog->set_hide_on_close(false);
	aboutDialog->set_program_name("PIG ~ Portable Image Gear");
	aboutDialog->set_version("0.0.1");
	aboutDialog->set_comments("A simple AppImage manager for Linux.");
	aboutDialog->set_logo_icon_name("application-x-executable");
	aboutDialog->set_authors({"Ryan Ferreira"});
	aboutDialog->set_website("https://github.com/ryanmferreira/pig-appimage-manager-cpp");
	aboutDialog->set_website_label("GitHub");
	aboutDialog->set_license_type(Gtk::License::LGPL_3_0);

	aboutDialog->signal_close_request().connect([aboutDialog]() { delete aboutDialog; return true; }, false);

	aboutDialog->present();
}