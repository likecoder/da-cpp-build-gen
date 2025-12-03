#pragma once

#include <string>
#include <vector>
#include <unordered_set>
#include <filesystem>

namespace fs = std::filesystem;

struct ProjectConfig {
    std::string project_name = "MyProject";
    std::string cpp_standard = "17";
    std::string build_type = "Release"; // Debug or Release
    std::string target_type = "executable"; // executable or static_library
    std::vector<std::string> include_dirs;
    std::vector<std::string> source_files;
    std::vector<std::string> libraries;
    std::vector<std::string> link_flags;
};

class Builder {
public:
    virtual ~Builder() = default;
    virtual void generate(const ProjectConfig& config) = 0;
protected:
    std::string get_compiler_flags(const ProjectConfig& config) const;
    std::string get_linker_flags(const ProjectConfig& config) const;
};
