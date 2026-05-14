#pragma once

#include <filesystem>
#include <string>

namespace helper::app_path {
std::filesystem::path GetProjectPath();
std::string GetProjectName();
void CreateFile(const std::string& fully_qualified_path);
bool VerifyExists(const std::string& fully_qualified_file_path);
}
