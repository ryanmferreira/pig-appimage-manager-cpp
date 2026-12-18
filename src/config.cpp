#include "config.hpp"

#include "fileManagement.hpp"
#include "utils.hpp"

#include <filesystem>
#include <fstream>
#include <optional>

extern FileManagement fileManager;

std::optional<toml::table> Config::getConfig() {
	const fs::path configPath = fileManager.getConfigFilePath();

	if (!fs::exists(configPath)) {
		return std::nullopt;
	}

	try {
		return toml::parse_file(configPath.string());
	} catch (const toml::parse_error& err) {
		Console::printError("Invalid config file " + configPath.string() + ": " + std::string(err.description()));

		return std::nullopt;
	}
}

FileResult Config::createConfigFile() {
	const fs::path configPath = fileManager.getConfigFilePath();

	auto result = fileManager.createFolder(configPath.parent_path());

	if (result.level == LogLevel::Error) {
		return {false, LogLevel::Error, "Could not create config directory: " + configPath.parent_path().string() + " - " + result.message};
	}

	toml::table config;

	if (fs::exists(configPath) && fs::is_regular_file(configPath)) {
		auto existing = getConfig();

		if (!existing) {
			return {false, LogLevel::Error, "Config file is invalid, not overwriting: " + configPath.string()};
		}

		config = std::move(*existing);
	}

	if (config.contains("outputDirectoryPath")) {
		return {true, LogLevel::Success, "Config file already up to date."};
	}

	config.insert_or_assign("outputDirectoryPath", fileManager.getOutputDirectoryPath().string());

	std::ofstream file(configPath);

	if (!file.is_open()) {
		return {false, LogLevel::Error, "Could not open config file for writing: " + configPath.string()};
	}

	file << config << '\n';
	file.close();

	if (file.fail()) {
		return {false, LogLevel::Error, "Failed to write config file: " + configPath.string()};
	}

	Console::printSuccess("Config file created successfully at: " + configPath.string());
	return {true, LogLevel::Success, "Config file created successfully."};
}

void Config::setOutputDirectoryPath(std::string newPath) {
	const fs::path configPath = fileManager.getConfigFilePath();

	auto config = getConfig();

	if (!config) {
		return;
	}

	config->insert_or_assign("outputDirectoryPath", newPath);

	std::ofstream file(configPath);

	if (!file.is_open()) {
		return;
	}

	file << *config << '\n';
	file.close();
}

fs::path Config::getOutputDirectoryPath() {
	auto config = getConfig();

	if (!config) {
		return {};
	}

	if (auto value = (*config)["outputDirectoryPath"].value<std::string>()) {
		return *value;
	}

	return {}; 
}