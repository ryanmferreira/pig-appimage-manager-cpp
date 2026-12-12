# PIG - Portable Image Gear

PIG is an `.AppImage` manager with two frontends: a GTK4 desktop window and a command-line interface. It keeps every AppImage isolated in its own directory, so binaries and their per-app data live together instead of being scattered around the system.

The project arose from specific needs of mine that various other managers fail to meet.

## Default Storage Path

Applications are managed inside:

```plaintext
~/Programs/AppImage/
```

Each app gets its own subdirectory, named after the file stem:

```plaintext
~/Programs/AppImage/
└── MyApp/
    ├── MyApp.AppImage
    └── MyApp.AppImage.home/   # optional, created by `pig home`
```

The path is defined in `include/fileManagement.hpp` (`FileManagement::defaultLocation`). A custom path is not configurable yet.

## Building From Source

### Prerequisites

* A C++23 compiler (GCC 13+ or Clang 16+)
* CMake 3.25+
* `pkg-config`
* GTKmm 4 development files
* Ninja (recommended, but any CMake generator works)

Install command on Arch Linux / CachyOS:

```bash
sudo pacman -S --needed base-devel cmake ninja pkgconf gtkmm-4.0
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

The binary will be located at `build/pig`.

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
```

The window lists the installed AppImages and offers:

* **Add** - pick an `.AppImage` file and copy it into the managed folder
* **Refresh** - rescan the managed folder
* **Run / Delete / Create .home folder** - per-app actions in the row menu

The same operations are available from the command line:

```bash
./build/pig help
./build/pig copy /path/to/application.AppImage
./build/pig show
./build/pig open /path/to/application.AppImage
./build/pig home /path/to/application.AppImage
./build/pig delete /path/to/application.AppImage
```

| Command | What it does |
| --- | --- |
| `copy <source>` | Copies the file to `~/Programs/AppImage/<stem>/<file>` and adds the owner execute permission |
| `show` | Scans the managed folder and lists the installed apps |
| `open <path>` | Launches the file as a detached subprocess (no shell involved) |
| `home <path>` | Creates a `<path>.home` directory next to the binary |
| `delete <path>` | Removes the **parent directory** of the given file (binary plus its `.home` data) |
| `help`, `--help`, `-h` | Shows the command list |

## Project Structure

```plaintext
.
├── .clang-format
├── CMakeLists.txt
├── compile_flags.txt
├── include
│   ├── arguments.hpp
│   ├── fileManagement.hpp
│   ├── main.hpp
│   ├── scanApps.hpp
│   ├── ui
│   │   └── mainWindow.hpp
│   └── utils.hpp
├── LICENSE
├── README.md
└── src
    ├── arguments.cpp
    ├── fileManagement.cpp
    ├── main.cpp
    ├── scanApps.cpp
    ├── ui
    │   └── mainWindow.cpp
    └── utils.cpp
```

## Current Limitations

* The storage path is hardcoded; there is no flag or config file to change it yet.
* `copy` does not replace an AppImage that is already installed.
* `delete` (CLI) removes the whole app directory without asking for confirmation. In the GTK interface, a confirmation dialog is shown.
* Only `.home` is created; the `.config` directory and the sandboxed launch are not implemented yet.

## Roadmap

### Phase 1: Core & Ingestion

* [x] **Default Path Resolution:** Use `~/Programs/AppImage/` and create it when missing.
* [x] **Directory Isolation:** Create a dedicated subdirectory for each application.
* [x] **Ingestion:** Copy the target `.AppImage` into its specific subdirectory.
* [x] **Permissions:** Apply executable permissions (`chmod +x`) programmatically.
* [x] **GTK Interface:** List, add, refresh, run, delete, and create `.home` folders from a native window.
* [ ] **Custom Path:** Accept a storage path via flag or configuration file.
* [ ] **Initialization & Launch:** Generate empty `.home` and `.config` directories adjacent to the binary *before* the initial execution, and launch the process with `HOME` pointing at the sandbox.
* [ ] **Replace:** Allow re-importing an existing app to update its binary.

### Phase 2: Desktop Integration

* [ ] **Asset Extraction:** Extract the embedded application icon from the `.AppImage` payload and write it to `~/.local/share/icons/PIG/`.
* [ ] **Desktop Entry:** Generate a compliant `.desktop` file in `~/.local/share/applications/` referencing the absolute paths of the binary and the extracted icon.
* [ ] **Purge System:** Implement a removal routine to delete the binary, its subdirectories, and the desktop shortcut, with an explicit prompt allowing the user to preserve configuration and save-game data.

### Future Backlog

* [ ] **Configuration Management:** Centralize global manager states in `~/.config/pig/` with schema migration support.
* [ ] **Update Engine:** Automate the download and replacement of existing `.AppImage` binaries.
* [ ] **Synchronization Watchdog:** Detect upstream file name changes and automatically rename active `.home` and `.config` directories to preserve data links.
* [ ] **Desktop Environment Bridging:** Inject host cursor, font, and GTK/Qt configuration trees directly into the sandboxed `.home` directories.
* [ ] **Third-Party Launchers:** Expose integration scripts to register managed binaries inside Steam (as a non-Steam game) and Lutris.
* [ ] **Monolithic Backup:** Compile all isolated data directories into a compressed archive (`.tar.gz`) for single-file disaster recovery.
