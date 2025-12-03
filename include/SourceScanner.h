#pragma once

#include <string>
#include <vector>
#include <unordered_set>
#include <filesystem>

namespace fs = std::filesystem;

class SourceScanner {
public:
    SourceScanner();
    
    void scan(const std::string& directory = ".");
    
    const std::vector<std::string>& get_source_files() const;
    const std::vector<std::string>& get_header_files() const;
    const std::vector<std::string>& get_include_directories() const;
    
    void add_exclude_directory(const std::string& dir);
    void add_exclude_pattern(const std::string& pattern);
    
private:
    void scan_directory(const fs::path& dir_path);
    bool should_exclude(const fs::path& path) const;
    bool is_source_file(const fs::path& path) const;
    bool is_header_file(const fs::path& path) const;
    
    std::vector<std::string> source_files_;
    std::vector<std::string> header_files_;
    std::vector<std::string> include_dirs_;
    std::unordered_set<std::string> exclude_dirs_;
    std::unordered_set<std::string> exclude_patterns_;
    std::unordered_set<std::string> processed_include_dirs_;
};
