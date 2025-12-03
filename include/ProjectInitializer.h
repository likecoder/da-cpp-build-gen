#pragma once

#include <string>

class ProjectInitializer {
public:
    bool initialize(const std::string& project_name, const std::string& directory = ".");
private:
    bool create_directory_structure(const std::string& base_dir) const;
    bool create_main_file(const std::string& base_dir, const std::string& project_name) const;
    bool create_header_file(const std::string& base_dir, const std::string& project_name) const;
    bool create_gitignore(const std::string& base_dir) const;
    bool create_readme(const std::string& base_dir, const std::string& project_name) const;
};
