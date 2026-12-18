#pragma once

#include "fileManagement.hpp"

#include <filesystem>
#include <toml++/toml.hpp>

class Config {
  public:
	FileResult createConfigFile();
	std::optional<toml::table> getConfig();

	void setOutputDirectoryPath(std::string newPath);
	fs::path getOutputDirectoryPath();
};