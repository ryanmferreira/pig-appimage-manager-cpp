<img src="assets/pig-appimage-manager.svg" alt="PIG logo" width="140">

# PIG - Portable Image Gear

PIG is an `.AppImage` manager with two frontends: a GTK4 desktop window and a command-line interface. It keeps every AppImage isolated in its own directory, so binaries and their per-app data live together instead of being scattered around the system.

![C++](https://img.shields.io/badge/C++-23-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![GTKmm](https://img.shields.io/badge/GTKmm-4-7FE719?style=for-the-badge&logo=gtk&logoColor=black)
![CMake](https://img.shields.io/badge/CMake-3.25+-064F8C?style=for-the-badge&logo=cmake&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)
![AppImage](https://img.shields.io/badge/AppImage-portable-F45E3C?style=for-the-badge&logo=appimage&logoColor=white)

---

The project arose from specific needs of mine that various other managers fail to meet.

![PIG main window](media/screenshot.png)

## Installation

### Arch Linux (AUR)

[![AUR](https://img.shields.io/badge/AUR-pig--appimage--manager-1793D1?style=for-the-badge&logo=archlinux&logoColor=white)](https://aur.archlinux.org/packages/pig-appimage-manager)

Install from the AUR:

```bash
paru -S pig-appimage-manager # or yay -S pig-appimage-manager
```

The package installs the `pig` executable, a desktop entry, and the application icon.

### From Source

See [Building From Source](#building-from-source) below.

## Default Storage Path

By default, applications are managed inside:

```plaintext
~/Programs/AppImage/
```

Each app gets its own subdirectory, named after the file stem:

```plaintext
~/Programs/AppImage/
└── MyApp/
    ├── MyApp.AppImage
    ├── MyApp.AppImage.home/     # optional, created from the GUI or `pig home`
    └── MyApp.AppImage.config/   # optional, created from the GUI
```

The path can be changed through the configuration file described below.

## Configuration

PIG stores its settings in:

```plaintext
$XDG_CONFIG_HOME/pig/config.toml   # or ~/.config/pig/config.toml
```

On the first run, PIG creates the file with the default storage path:

```toml
outputDirectoryPath = "/home/<user>/Programs/AppImage"
```

To use another directory, edit `outputDirectoryPath` and restart PIG. The directory must already exist; if it does not, PIG falls back to `~/Programs/AppImage/`.

## Building From Source

### Prerequisites

* A C++23 compiler (GCC 13+ or Clang 16+)
* CMake 3.25+
* `pkg-config` (`pkgconf` on Arch Linux)
* GTKmm 4 development files
* toml++ development files (`tomlplusplus`)
* Ninja (recommended, but any CMake generator works)

Install command on Arch Linux / CachyOS:

```bash
sudo pacman -S --needed base-devel cmake ninja pkgconf gtkmm-4.0 tomlplusplus
```

### Compilation Steps

1. Configure the project (out-of-source build):

    ```bash
    cmake -S . -B build -G Ninja
    ```

2. Compile:

    ```bash
    cmake --build build
    ```

3. (Optional) Install system-wide:

    ```bash
    sudo cmake --install build
    ```

    This installs the `pig` executable, the `pig-appimage-manager.desktop` entry, and the application icon. Use `--prefix` to install elsewhere, for example:

    ```bash
    cmake --install build --prefix ~/.local
    ```

Without installing, the binary is located at `build/pig`.

Useful variations:

```bash
# Release build
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build

# Explicit compiler
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=clang++

# Rebuild everything to see all compiler warnings
cmake --build build --clean-first
```

The project enables `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion` for GCC and Clang.

CMake also exports `build/compile_commands.json`, which editors and `clangd` can use for completion and diagnostics.

## Usage

Running `pig` with no arguments opens the GTK interface:

```bash
./build/pig
# or, if installed:
pig
```

The window has an **Applications** page and a **Settings** page (currently a placeholder). The Applications page lists the installed AppImages and offers:

* **Add** - pick an `.AppImage` file and copy it into the managed folder
* **Refresh** - rescan the managed folder
* **Play** - launch an installed app
* **Row menu** - Purge app (with confirmation dialog), Open in file manager, Create/Delete `.home` folder, Create/Delete `.config` folder
* **Main menu** - About dialog

The main operations are also available from the command line:

```bash
./build/pig help
./build/pig copy /path/to/application.AppImage
./build/pig show
./build/pig open /path/to/application.AppImage
./build/pig home /path/to/application.AppImage
./build/pig delete /path/to/application.AppImage
./build/pig version
```

| Command | What it does |
| --- | --- |
| `copy <source>` | Copies the file to `<storage>/<stem>/<file>` (default storage is `~/Programs/AppImage/`), replacing an existing copy, and adds the owner execute permission |
| `show` | Scans the managed folder and lists the installed apps |
| `open <path>` | Launches the file as a detached subprocess (no shell involved) |
| `home <path>` | Creates a `<path>.home` directory next to the binary |
| `delete <path>` | Uninstalls an app by removing its parent directory (binary plus `.home`/`.config` data) |
| `version`, `--version`, `-v` | Shows the program version |
| `help`, `--help`, `-h` | Shows the command list |

## Project Structure

```plaintext
.
├── .clang-format
├── assets
│   └── pig-appimage-manager.svg
├── CMakeLists.txt
├── compile_flags.txt
├── data
│   └── pig-appimage-manager.desktop
├── include
│   ├── arguments.hpp
│   ├── config.hpp
│   ├── fileManagement.hpp
│   ├── main.hpp
│   ├── scanApps.hpp
│   ├── ui
│   │   └── mainWindow.hpp
│   └── utils.hpp
├── LICENSE
├── media
│   └── screenshot.png
├── README.md
└── src
    ├── arguments.cpp
    ├── config.cpp
    ├── fileManagement.cpp
    ├── main.cpp
    ├── scanApps.cpp
    ├── ui
    │   └── mainWindow.cpp
    └── utils.cpp
```

## Current Limitations

* The storage path can only be changed by editing `config.toml` manually; there is no CLI flag or Settings UI yet.
* The Settings page is currently a placeholder.
* `delete` (CLI) removes the whole app directory without asking for confirmation. In the GTK interface, a confirmation dialog is shown.
* `.home` and `.config` portable mode folders rely on the AppImage runtime itself (supported by AppImages built in 2017 or later); older AppImages ignore them.

## Roadmap

### Phase 1: Core & Ingestion

* [x] **Default Path Resolution:** Use `~/Programs/AppImage/` and create it when missing.
* [x] **Directory Isolation:** Create a dedicated subdirectory for each application.
* [x] **Ingestion:** Copy the target `.AppImage` into its specific subdirectory.
* [x] **Permissions:** Apply executable permissions (`chmod +x`) programmatically.
* [x] **GTK Interface:** List, add, refresh, launch, purge, open the app folder, and create/remove sandbox folders from a native window.
* [x] **Custom Path:** Accept a storage path via the `config.toml` configuration file.
* [x] **Sandbox Folders:** Create `<binary>.home` and `<binary>.config` directories next to the binary.
* [x] **Sandboxed Launch:** The AppImage runtime automatically uses the adjacent `.home`/`.config` folders as `HOME`/`XDG_CONFIG_HOME` in portable mode.
* [x] **Replace:** Re-importing an existing app copies over its binary.

### Phase 2: Desktop Integration

* [ ] **Asset Extraction:** Extract the embedded application icon from the `.AppImage` payload and write it to `~/.local/share/icons/PIG/`.
* [ ] **Desktop Entry:** Generate a compliant `.desktop` file in `~/.local/share/applications/` referencing the absolute paths of the binary and the extracted icon.
* [ ] **Purge System:** Implement a removal routine to delete the binary, its subdirectories, and the desktop shortcut, with an explicit prompt allowing the user to preserve configuration and save-game data.

### Future Backlog

* [ ] **Configuration Management:** Expand `config.toml` to cover more manager settings and add schema migration support.
* [ ] **Settings UI:** Expose configuration options, including the storage path, from the GTK Settings page.
* [ ] **Update Engine:** Automate the download and replacement of existing `.AppImage` binaries.
* [ ] **Synchronization Watchdog:** Detect upstream file name changes and automatically rename active `.home` and `.config` directories to preserve data links.
* [ ] **Desktop Environment Bridging:** Inject host cursor, font, and GTK/Qt configuration trees directly into the sandboxed `.home` directories.
* [ ] **Third-Party Launchers:** Expose integration scripts to register managed binaries inside Steam (as a non-Steam game) and Lutris.
* [ ] **Monolithic Backup:** Compile all isolated data directories into a compressed archive (`.tar.gz`) for single-file disaster recovery.
