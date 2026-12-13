#include "ui/mainWindow.hpp"

#include "scanApps.hpp"
#include "utils.hpp"

#include <giomm/asyncresult.h>
#include <glibmm/refptr.h>
#include <gtkmm/separator.h>
#include <string>
#include <vector>

namespace {
Gtk::Button* makeMenuButton() {
	auto* button = Gtk::make_managed<Gtk::Button>();
	button->set_hexpand(true);
	button->add_css_class("flat");

	return button;
}

Gtk::Separator* makeSeparator() {
	auto* separator = Gtk::make_managed<Gtk::Separator>(Gtk::Orientation::HORIZONTAL);
	separator->set_margin_top(4);
	separator->set_margin_bottom(4);

	return separator;
}
} // namespace

MainWindow::MainWindow() {
	// ---- Window ----
	set_title("PIG ~ AppImage Manager ~ " + Utils::greetings());
	set_default_size(880, 560);

	set_decorated(false);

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
        margin: 8px;
        padding: 4px;
    }

    .navigation-sidebar         { background: transparent; }
    .navigation-sidebar row     { border-radius: 12px; }

    .app-card,
    .app-card row,
	.app-card viewport          { border-radius: 12px; }

    .app-list {
        background-color: @theme_base_color;
        padding: 4px;
    }
	)");

	Gtk::StyleProvider::add_provider_for_display(Gdk::Display::get_default(), css, GTK_STYLE_PROVIDER_PRIORITY_USER);

	// ---- Header Bar ----
	auto* header = Gtk::make_managed<Gtk::HeaderBar>();
	auto* header_handler = Gtk::make_managed<Gtk::WindowHandle>();
	header_handler->set_child(*header);

	header->set_show_title_buttons(true);

	// ---- Menu Button ----
	auto* menuButton = Gtk::make_managed<Gtk::MenuButton>();
	menuButton->set_icon_name("open-menu-symbolic");
	menuButton->add_css_class("flat");
	menuButton->set_tooltip_text("Menu");

	auto* pop = Gtk::make_managed<Gtk::Popover>();
	pop->add_css_class("menu");

	auto* popBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 2);
	popBox->set_margin(6);

	auto* aboutButton = Gtk::make_managed<Gtk::Button>("About");
	aboutButton->add_css_class("flat");

	aboutButton->signal_clicked().connect([this, pop]() {
		showAboutDialog();
		pop->popdown();
	});

	popBox->append(*aboutButton);
	pop->set_child(*popBox);

	menuButton->set_popover(*pop);
	header->pack_start(*menuButton);

	// ---- Sidebar ----
	sidebar.add_css_class("navigation-sidebar");
	sidebar.set_selection_mode(Gtk::SelectionMode::SINGLE);
	sidebar.set_vexpand(true);

	stack.add(*loadApps(), "apps");

	auto* card = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 10);
	card->add_css_class("sidebar-card");
	card->set_size_request(220, -1);
	card->set_hexpand(false);

	// App identity (brand) at the top of the sidebar
	auto* brand = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 0);
	brand->set_margin_start(10);
	brand->set_margin_end(10);
	brand->set_margin_top(10);
	brand->set_margin_bottom(12);

	auto* appTitle = Gtk::make_managed<Gtk::Label>("PIG");
	appTitle->add_css_class("title-2");
	appTitle->set_xalign(0);

	auto* appSubtitle = Gtk::make_managed<Gtk::Label>("AppImage Manager");
	appSubtitle->add_css_class("dim-label");
	appSubtitle->add_css_class("caption");
	appSubtitle->set_xalign(0);

	brand->append(*appTitle);
	brand->append(*appSubtitle);
	brand->append(*makeSeparator());

	// Single navigation row, marked as the current page
	auto* appsRow = Gtk::make_managed<Gtk::ListBoxRow>();
	auto* appsBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL, 12);
	appsBox->set_margin_start(8);
	appsBox->set_margin_end(8);

	auto* appsIcon = Gtk::make_managed<Gtk::Image>();
	appsIcon->set_from_icon_name("application-x-executable-symbolic");

	auto* appsLabel = Gtk::make_managed<Gtk::Label>("Applications");
	appsLabel->set_xalign(0);
	appsLabel->set_hexpand(true);

	appsBox->append(*appsIcon);
	appsBox->append(*appsLabel);
	appsRow->set_child(*appsBox);

	sidebar.append(*appsRow);
	sidebar.select_row(*appsRow);

	card->append(*brand);
	card->append(sidebar);

	// ---- Layout ----
	auto* content = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL);
	content->set_hexpand(true);
	content->set_vexpand(true);
	content->append(stack);

	auto* body = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL);
	body->set_hexpand(true);
	body->set_vexpand(true);
	body->append(*card);
	body->append(*content);

	auto* root = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL);
	root->set_expand(true);
	root->append(*header_handler);
	root->append(*body);

	set_child(*root);
}

int MainWindow::initializeWindow(int argc, char* argv[]) {
	auto app = Gtk::Application::create("com.ryanf.pig");

	return app->make_window_and_run<MainWindow>(argc, argv);
}

Gtk::Widget* MainWindow::loadApps() {
	auto* outer = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 18);
	outer->set_margin(24);

	auto* buttonBox = Gtk::make_managed<Gtk::Box>();
	buttonBox->set_orientation(Gtk::Orientation::HORIZONTAL);
	buttonBox->set_hexpand(true);
	buttonBox->set_spacing(8);
	buttonBox->set_valign(Gtk::Align::CENTER);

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
		updateAppList();
	});

	appList = Gtk::make_managed<Gtk::ListBox>();
	appList->add_css_class("app-list");
	appList->set_expand(true);

	stats = Gtk::make_managed<Gtk::Label>();
	stats->add_css_class("dim-label");
	stats->add_css_class("caption");
	stats->set_xalign(0);

	auto* title = Gtk::make_managed<Gtk::Label>("Applications");
	title->add_css_class("title-1");
	title->set_xalign(0);

	auto* search = Gtk::make_managed<Gtk::SearchEntry>();
	search->set_placeholder_text("Search applications...");
	search->set_size_request(320, -1);
	search->set_hexpand(true);
	search->set_tooltip_text("Search installed applications");

	auto* heading = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 2);
	heading->set_hexpand(true);
	heading->append(*title);
	heading->append(*stats);

	buttonBox->append(*search);
	buttonBox->append(*refreshButton);
	buttonBox->append(*addButton);

	auto* scroll = Gtk::make_managed<Gtk::ScrolledWindow>();
	scroll->set_child(*appList);
	scroll->add_css_class("app-card");
	scroll->set_expand(true);

	outer->append(*heading);
	outer->append(*buttonBox);
	outer->append(*scroll);

	updateAppList();

	return outer;
}

void MainWindow::updateAppList() {
	appList->remove_all();

	std::vector<AppImageApp> installedApps = scanInstalledApps(fm.outputDirectoryPath);

	std::string text = std::to_string(installedApps.size()) + " apps installed";

	stats->set_text(text);
	stats->add_css_class("dim-label");
	stats->set_halign(Gtk::Align::START);

	for (const AppImageApp& app : installedApps) {
		addAppRow(app);
	}
}

void MainWindow::addAppRow(const AppImageApp& app) {
	/* Expected layout:
	  +--------------------------+
	  | [icon] App Name                                 < :  |
	  | /path/to/app                                         |
	  +--------------------------+
	*/

	auto* row = Gtk::make_managed<Gtk::ListBoxRow>();

	auto* hbox = Gtk::make_managed<Gtk::Box>();
	hbox->set_orientation(Gtk::Orientation::HORIZONTAL);
	hbox->set_spacing(12);
	hbox->set_margin(12);

	// Create a vertical box to hold the app and path labels
	auto* vbox = Gtk::make_managed<Gtk::Box>();
	vbox->set_hexpand(true);
	vbox->set_orientation(Gtk::Orientation::VERTICAL);
	vbox->set_halign(Gtk::Align::FILL);
	vbox->set_valign(Gtk::Align::CENTER);
	vbox->set_spacing(2);

	// Create a horizontal box to hold the icon and app name
	auto* ibox = Gtk::make_managed<Gtk::Box>();
	ibox->set_orientation(Gtk::Orientation::HORIZONTAL);
	ibox->set_spacing(12);

	auto* icon = Gtk::make_managed<Gtk::Image>();
	icon->set_from_icon_name("application-x-executable-symbolic");
	icon->set_pixel_size(28);

	auto* name_label = Gtk::make_managed<Gtk::Label>(app.appName);
	name_label->add_css_class("heading");
	name_label->set_xalign(0);
	name_label->set_ellipsize(Pango::EllipsizeMode::END);

	auto* path_label = Gtk::make_managed<Gtk::Label>(app.appPath.string());

	path_label->set_ellipsize(Pango::EllipsizeMode::START);
	path_label->set_xalign(0);
	path_label->add_css_class("dim-label");

	// Create a "launch" button for the app

	auto* launch = Gtk::make_managed<Gtk::Button>();
	launch->set_icon_name("media-playback-start-symbolic");
	launch->add_css_class("flat");
	launch->set_tooltip_text("Launch " + app.appName);

	launch->signal_clicked().connect([app]() {
		fs::path filePath = app.appPath;
		fm.launchApp(filePath);
	});

	// Create a "more" button with a popover menu for additional actions

	auto* more = Gtk::make_managed<Gtk::MenuButton>();
	more->set_icon_name("view-more-symbolic");
	more->add_css_class("flat");
	more->set_tooltip_text("More options for " + app.appName);

	// Create a popover menu for the "more" button

	auto* pop = Gtk::make_managed<Gtk::Popover>();
	pop->add_css_class("menu");

	auto* popBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 2);
	popBox->set_margin(6);

	auto* uninstallBtn = makeMenuButton();
	uninstallBtn->set_label("Uninstall");
	uninstallBtn->add_css_class("destructive-action");

	auto* homeBtn = makeMenuButton();
	homeBtn->set_label(app.hasHomeFolder ? "Delete .home folder" : "Create .home folder");

	auto* configBtn = makeMenuButton();
	configBtn->set_label(app.hasConfigFolder ? "Delete .config folder" : "Create .config folder");

	uninstallBtn->signal_clicked().connect([this, pop, app]() {
		fs::path filePath = app.appPath;
		pop->popdown();
		confirmUninstall(filePath);
	});

	homeBtn->signal_clicked().connect([this, pop, app]() {
		fs::path filePath = app.appPath;
		pop->popdown();
		toggleSandboxFolder(filePath, "home");
	});

	configBtn->signal_clicked().connect([this, pop, app]() {
		fs::path filePath = app.appPath;
		pop->popdown();
		toggleSandboxFolder(filePath, "config");
	});

	popBox->append(*uninstallBtn);
	popBox->append(*makeSeparator());
	popBox->append(*homeBtn);
	popBox->append(*configBtn);

	pop->set_child(*popBox);
	more->set_popover(*pop);

	// Group the row actions so they stay vertically centered
	auto* actions = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL, 4);
	actions->set_valign(Gtk::Align::CENTER);
	actions->append(*launch);
	actions->append(*more);

	// Add widgets to the row

	ibox->append(*icon);
	ibox->append(*name_label);

	vbox->append(*ibox);
	vbox->append(*path_label);

	vbox->set_tooltip_text(app.appPath.string());

	hbox->append(*vbox);
	hbox->append(*actions);

	row->set_child(*hbox);

	appList->append(*row);
}

void MainWindow::showAddDialog() {
	auto dialog = Gtk::FileDialog::create();
	dialog->set_title("Select an AppImage file to add");

	auto filters = Gio::ListStore<Gtk::FileFilter>::create();

	auto filterAppImage = Gtk::FileFilter::create();
	filterAppImage->set_name("AppImage files");

	std::vector<std::string> patterns = {"*.AppImage", "*.appimage", "*.Appimage", "*.appImage", "*.APPIMAGE"};

	for (const std::string& pattern : patterns) {
		filterAppImage->add_pattern(pattern);
	}

	filters->append(filterAppImage);

	dialog->set_filters(filters);
	dialog->set_default_filter(filterAppImage);

	dialog->open(*this, [this, dialog](const Glib::RefPtr<Gio::AsyncResult>& result) {
		try {
			auto file = dialog->open_finish(result);
			fs::path sourcePath = file->get_path();

			FileResult fileResult = fm.copyFile(sourcePath);

			updateAppList();
		} catch (const Gtk::DialogError& err) {
			// TODO: Handle dialog error
		} catch (const Glib::Error& err) {
			// TODO: Handle Glib error
		}
	});
}

void MainWindow::toggleSandboxFolder(const fs::path& appPath, const std::string& kind) {
	bool exists = fm.checkAppSandboxFolderExists(appPath, kind).ok;
	FileResult result = exists ? fm.removeAppSandboxFolder(appPath, kind) : fm.createAppSandboxFolder(appPath, kind);

	showMessage(result.message);

	updateAppList();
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

			FileResult fileResult = fm.destroyApp(filePath);

			updateAppList();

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
	auto* about = new Gtk::AboutDialog();
	about->set_modal(true);
	about->set_hide_on_close(false);

	about->set_program_name("PIG ~ Portable Image Gear");
	about->set_version("0.0.1");
	about->set_comments("A simple AppImage manager for Linux.");
	about->set_logo_icon_name("application-x-executable");
	about->set_authors({"Ryan Ferreira"});
	about->set_website("https://github.com/ryanmferreira/pig-appimage-manager-cpp");
	about->set_website_label("GitHub");
	about->set_license_type(Gtk::License::LGPL_3_0);

	about->signal_close_request().connect([about]() { delete about; return true; }, false);

	about->present();
}