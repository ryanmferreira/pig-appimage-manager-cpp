#include "ui/mainWindow.hpp"

#include "scanApps.hpp"

#include <giomm/asyncresult.h>
#include <glibmm/refptr.h>
#include <string>
#include <vector>

namespace {
Gtk::Button* makeMenuButton() {
	auto* button = Gtk::make_managed<Gtk::Button>();
	button->set_hexpand(true);
	button->add_css_class("flat");

	return button;
}
} // namespace

MainWindow::MainWindow() {
	set_title("PIG ~ AppImage Manager");
	set_default_size(720, 480);

	auto* header = Gtk::make_managed<Gtk::HeaderBar>();

	auto* search = Gtk::make_managed<Gtk::SearchEntry>();
	search->set_placeholder_text("Search applications...");
	search->set_size_request(360, -1);

	header->set_title_widget(*search);
	set_titlebar(*header);

	auto* menuBtn = Gtk::make_managed<Gtk::MenuButton>();
	menuBtn->set_icon_name("open-menu-symbolic");

	auto* pop = Gtk::make_managed<Gtk::Popover>();
	auto* popBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 2);

	auto* aboutBtn = Gtk::make_managed<Gtk::Button>("About");
	aboutBtn->add_css_class("flat");

	aboutBtn->signal_clicked().connect([this, pop]() {
		showAboutDialog();
		pop->popdown();
	});

	popBox->append(*aboutBtn);
	pop->set_child(*popBox);

	menuBtn->set_popover(*pop);

	header->pack_end(*menuBtn);

	// ----------- CSS -----------
	auto css = Gtk::CssProvider::create();

	css->load_from_data(R"(
    headerbar     { background-color: #222226; border: none; box-shadow: none; }
	list, row, scroll { border-radius: 12px; }

	.app-card viewport,
	.app-card list,
	.app-card row {
		border-radius: 12px;
	}
	)");

	Gtk::StyleProvider::add_provider_for_display(Gdk::Display::get_default(), css, GTK_STYLE_PROVIDER_PRIORITY_USER);

	m_stack.add(*loadApps(), "apps");

	// ----------- Layout -----------
	auto* right = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL);

	right->set_expand(true);
	right->append(m_stack);

	auto* root = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL);
	root->append(*right);

	set_child(*root);
}

int MainWindow::initializeWindow(int argc, char* argv[]) {
	auto app = Gtk::Application::create("com.ryanf.pig");

	return app->make_window_and_run<MainWindow>(argc, argv);
}

Gtk::Widget* MainWindow::loadApps() {
	auto* outer = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 12);
	outer->set_margin(28);

	auto* btn_box = Gtk::make_managed<Gtk::Box>();
	btn_box->set_orientation(Gtk::Orientation::HORIZONTAL);
	btn_box->set_hexpand(true);
	btn_box->set_spacing(16);

	auto* add_btn = Gtk::make_managed<Gtk::Button>();
	add_btn->set_icon_name("list-add-symbolic");
	add_btn->add_css_class("suggested-action");
	add_btn->set_tooltip_text("Add an AppImage file to the default folder");

	auto* refresh_btn = Gtk::make_managed<Gtk::Button>();
	refresh_btn->set_icon_name("view-refresh-symbolic");
	refresh_btn->set_tooltip_text("Refresh the list of installed AppImages");

	add_btn->signal_clicked().connect([this]() {
		showAddDialog();
	});

	refresh_btn->signal_clicked().connect([this]() {
		updateAppList();
	});

	m_app_list = Gtk::make_managed<Gtk::ListBox>();
	m_app_list->add_css_class("app-list");
	m_app_list->set_expand(true);

	stats = Gtk::make_managed<Gtk::Label>();

	auto* title = Gtk::make_managed<Gtk::Label>("Applications");
	title->add_css_class("title-1");
	title->set_hexpand(true);
	title->set_halign(Gtk::Align::START);

	btn_box->append(*title);
	btn_box->append(*refresh_btn);
	btn_box->append(*add_btn);

	auto* scroll = Gtk::make_managed<Gtk::ScrolledWindow>();
	scroll->set_child(*m_app_list);
	scroll->add_css_class("app-card");
	scroll->set_expand(true);

	outer->append(*btn_box);
	outer->append(*stats);
	outer->append(*scroll);

	updateAppList();

	return outer;
}

void MainWindow::updateAppList() {
	m_app_list->remove_all();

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
	  +------------------------------------------------------+
	  | [icon] App Name                                 < :  |
	  | /path/to/app                                         |
	  +------------------------------------------------------+
	*/

	auto* row = Gtk::make_managed<Gtk::ListBoxRow>();

	auto* hbox = Gtk::make_managed<Gtk::Box>();
	hbox->set_orientation(Gtk::Orientation::HORIZONTAL);
	hbox->set_spacing(16);
	hbox->set_margin(16);

	// Create a vertical box to hold the app and path labels
	auto* vbox = Gtk::make_managed<Gtk::Box>();
	vbox->set_hexpand(true);
	vbox->set_orientation(Gtk::Orientation::VERTICAL);
	vbox->set_halign(Gtk::Align::START);
	vbox->set_spacing(16);

	// Create a horizontal box to hold the icon and app name
	auto* ibox = Gtk::make_managed<Gtk::Box>();
	ibox->set_orientation(Gtk::Orientation::HORIZONTAL);
	ibox->set_spacing(16);

	auto* icon = Gtk::make_managed<Gtk::Image>();
	icon->set_from_icon_name("application-x-executable-symbolic");

	auto* name_label = Gtk::make_managed<Gtk::Label>(app.appName);

	auto* path_label = Gtk::make_managed<Gtk::Label>(app.appPath.string());

	path_label->set_ellipsize(Pango::EllipsizeMode::START);
	path_label->set_xalign(0);
	path_label->add_css_class("dim-label");

	// Create a "launch" button for the app

	auto* launch = Gtk::make_managed<Gtk::Button>();
	launch->set_icon_name("media-playback-start-symbolic");
	launch->add_css_class("flat");
	launch->set_tooltip_text("Launch " + app.appName);
	launch->set_halign(Gtk::Align::END);

	launch->signal_clicked().connect([app]() {
		fs::path filePath = app.appPath;
		fm.launchApp(filePath);
	});

	// Create a "more" button with a popover menu for additional actions

	auto* more = Gtk::make_managed<Gtk::MenuButton>();
	more->set_icon_name("view-more-symbolic");
	more->add_css_class("flat");
	more->set_tooltip_text("More options for " + app.appName);
	more->set_halign(Gtk::Align::END);

	// Create a popover menu for the "more" button

	auto* pop = Gtk::make_managed<Gtk::Popover>();
	auto* popBox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, 2);

	auto* uninstallBtn = makeMenuButton();
	uninstallBtn->set_label("Uninstall");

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
	popBox->append(*homeBtn);
	popBox->append(*configBtn);

	pop->set_child(*popBox);
	more->set_popover(*pop);

	// Add widgets to the row

	ibox->append(*icon);
	ibox->append(*name_label);

	vbox->append(*ibox);
	vbox->append(*path_label);

	vbox->set_tooltip_text(app.appPath.string());

	hbox->append(*vbox);
	hbox->append(*launch);
	hbox->append(*more);

	row->set_child(*hbox);

	m_app_list->append(*row);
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