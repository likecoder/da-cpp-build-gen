#include "project_config.h"
#include <stdexcept>
#include <algorithm>

ProjectConfig::ProjectConfig() {
    initialize_defaults();
}

void ProjectConfig::initialize_defaults() {
    project_name_ = "my_project";
    target_type_ = TargetType::EXECUTABLE;
    build_mode_ = BuildMode::DEBUG;
    cpp_standard_ = CppStandard::CPP17;
    output_directory_ = "build";
    source_directory_ = "src";
    include_directory_ = "include";
    dependencies_.clear();
    include_dirs_.clear();
    compile_options_.clear();
    link_options_.clear();
}

void ProjectConfig::set_project_name(const std::string& name) {
    if (name.empty()) {
        throw std::invalid_argument("Project name cannot be empty");
    }
    project_name_ = name;
}

std::string ProjectConfig::get_project_name() const {
    return project_name_;
}

void ProjectConfig::set_target_type(TargetType type) {
    target_type_ = type;
}

TargetType ProjectConfig::get_target_type() const {
    return target_type_;
}

std::string ProjectConfig::get_target_type_string() const {
    switch (target_type_) {
        case TargetType::EXECUTABLE: return "EXECUTABLE";
        case TargetType::STATIC_LIB: return "STATIC_LIBRARY";
        case TargetType::SHARED_LIB: return "SHARED_LIBRARY";
        default: return "EXECUTABLE";
    }
}

void ProjectConfig::set_build_mode(BuildMode mode) {
    build_mode_ = mode;
}

BuildMode ProjectConfig::get_build_mode() const {
    return build_mode_;
}

std::string ProjectConfig::get_build_mode_string() const {
    switch (build_mode_) {
        case BuildMode::DEBUG: return "Debug";
        case BuildMode::RELEASE: return "Release";
        case BuildMode::RELWITHDEBINFO: return "RelWithDebInfo";
        default: return "Debug";
    }
}

void ProjectConfig::set_cpp_standard(CppStandard standard) {
    cpp_standard_ = standard;
}

CppStandard ProjectConfig::get_cpp_standard() const {
    return cpp_standard_;
}

std::string ProjectConfig::get_cpp_standard_string() const {
    switch (cpp_standard_) {
        case CppStandard::CPP11: return "11";
        case CppStandard::CPP14: return "14";
        case CppStandard::CPP17: return "17";
        case CppStandard::CPP20: return "20";
        case CppStandard::CPP23: return "23";
        default: return "17";
    }
}

void ProjectConfig::set_output_directory(const fs::path& dir) {
    output_directory_ = dir;
}

fs::path ProjectConfig::get_output_directory() const {
    return output_directory_;
}

void ProjectConfig::set_source_directory(const fs::path& dir) {
    source_directory_ = dir;
}

fs::path ProjectConfig::get_source_directory() const {
    return source_directory_;
}

void ProjectConfig::set_include_directory(const fs::path& dir) {
    include_directory_ = dir;
}

fs::path ProjectConfig::get_include_directory() const {
    return include_directory_;
}

void ProjectConfig::add_dependency(const std::string& dep) {
    if (!dep.empty()) {
        dependencies_.push_back(dep);
    }
}

const std::vector<std::string>& ProjectConfig::get_dependencies() const {
    return dependencies_;
}

void ProjectConfig::add_include_dir(const fs::path& dir) {
    if (!dir.empty()) {
        include_dirs_.push_back(dir);
    }
}

const std::vector<fs::path>& ProjectConfig::get_include_dirs() const {
    return include_dirs_;
}

void ProjectConfig::add_compile_option(const std::string& option) {
    if (!option.empty()) {
        compile_options_.push_back(option);
    }
}

const std::vector<std::string>& ProjectConfig::get_compile_options() const {
    return compile_options_;
}

void ProjectConfig::add_link_option(const std::string& option) {
    if (!option.empty()) {
        link_options_.push_back(option);
    }
}

const std::vector<std::string>& ProjectConfig::get_link_options() const {
    return link_options_;
}

std::vector<std::string> ProjectConfig::get_compiler_flags() const {
    std::vector<std::string> flags = get_default_compiler_flags();
    flags.insert(flags.end(), compile_options_.begin(), compile_options_.end());
    return flags;
}

std::vector<std::string> ProjectConfig::get_default_compiler_flags() const {
    std::vector<std::string> flags;
    
    // C++标准
    flags.push_back("-std=c++" + get_cpp_standard_string());
    
    // 构建模式相关标志
    switch (build_mode_) {
        case BuildMode::DEBUG:
            flags.push_back("-g");
            flags.push_back("-O0");
            flags.push_back("-Wall");
            flags.push_back("-Wextra");
            flags.push_back("-pedantic");
            break;
        case BuildMode::RELEASE:
            flags.push_back("-O3");
            flags.push_back("-DNDEBUG");
            flags.push_back("-Wall");
            break;
        case BuildMode::RELWITHDEBINFO:
            flags.push_back("-O2");
            flags.push_back("-g");
            flags.push_back("-DNDEBUG");
            flags.push_back("-Wall");
            break;
    }
    
    // 包含目录
    for (const auto& dir : include_dirs_) {
        flags.push_back("-I" + dir.string());
    }
    
    return flags;
}

std::vector<std::string> ProjectConfig::get_linker_flags() const {
    std::vector<std::string> flags = get_default_linker_flags();
    flags.insert(flags.end(), link_options_.begin(), link_options_.end());
    return flags;
}

std::vector<std::string> ProjectConfig::get_default_linker_flags() const {
    std::vector<std::string> flags;
    
    // 依赖库
    for (const auto& dep : dependencies_) {
        flags.push_back("-l" + dep);
    }
    
    return flags;
}

bool ProjectConfig::is_valid() const {
    return !project_name_.empty();
}

void ProjectConfig::reset_to_defaults() {
    initialize_defaults();
}
