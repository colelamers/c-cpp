#include "app_path.hpp"
#include <filesystem>
#include <fstream>
#include <string>

namespace helper::app_path {
// todo; this is not safe if this ever moves because of __FILE__
// so if it ever moves, you need to revise the code
// Returns project name, assuming root of project is name
std::filesystem::path
GetProjectPath() {
    // Process:
    // project_root/src/sub_dir/file.cpp
    // project_root/src/sub_dir/
    // project_root/src/
    // project_root/
    return std::filesystem::absolute(__FILE__)
        .parent_path().parent_path().parent_path();
}

std::string
GetProjectName(){
    return GetProjectPath().filename().string();
}

void
CreateFile(const std::string& fully_qualified_file_path) {
    std::filesystem::path file_path = std::filesystem::absolute(fully_qualified_file_path);

    // Create folder if it doesn't exist
    if (!std::filesystem::is_directory(file_path.parent_path())) {
        std::filesystem::create_directories(file_path.parent_path());
    }

    // Create the file if it doesn't exist
    if (!std::filesystem::exists(file_path)) {
        std::ofstream ofs(file_path);
    }
}

bool
VerifyExists(const std::string& fully_qualified_file_path) {
    std::filesystem::path file_path(fully_qualified_file_path);
    return std::filesystem::exists(file_path);
}
}
