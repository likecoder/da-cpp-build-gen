#include "SourceScanner.h"
#include <algorithm>
#include <cctype>

SourceScanner::SourceScanner() {
    // Default exclude directories
    exclude_dirs_.insert("build");
    exclude_dirs_.insert("Build");
    exclude_dirs_.insert("BUILD");
    exclude_dirs_.insert(".git");
    exclude_dirs_.insert(".svn");
    exclude_dirs_.insert(".hg");
    
    // Default exclude patterns
    exclude_patterns_.insert(".gitignore");
    exclude_patterns_.insert(".DS_Store");
}

void SourceScanner::scan(const std::string& directory) {
    source_files_.clear();
    header_files_.clear();
    include_dirs_.clear();
    processed_include_dirs_.clear();
    
    scan_directory(fs::path(directory));
    
    // Add include directories from header files
    for (const auto& header_file : header_files_) {
        fs::path header_path(header_file);
        std::string dir = header_path.parent_path().string();
        if (processed_include_dirs_.find(dir) == processed_include_dirs_.end()) {
            include_dirs_.push_back(dir);
            processed_include_dirs_.insert(dir);
        }
    }
}

void SourceScanner::scan_directory(const fs::path& dir_path) {
    if (!fs::exists(dir_path) || !fs::is_directory(dir_path)) {
        return;
    }
    
    if (should_exclude(dir_path)) {
        return;
    }
    
    try {
        for (const auto& entry : fs::directory_iterator(dir_path)) {
            const fs::path& path = entry.path();
            
            if (should_exclude(path)) {
                continue;
            }
            
            if (fs::is_directory(path)) {
                scan_directory(path);
            } else if (fs::is_regular_file(path)) {
                if (is_source_file(path)) {
                    source_files_.push_back(path.string());
                    
                    // Add the source directory as include directory
                    std::string dir = path.parent_path().string();
                    if (processed_include_dirs_.find(dir) == processed_include_dirs_.end()) {
                        include_dirs_.push_back(dir);
                        processed_include_dirs_.insert(dir);
                    }
                } else if (is_header_file(path)) {
                    header_files_.push_back(path.string());
                    
                    // Add the header directory as include directory
                    std::string dir = path.parent_path().string();
                    if (processed_include_dirs_.find(dir) == processed_include_dirs_.end()) {
                        include_dirs_.push_back(dir);
                        processed_include_dirs_.insert(dir);
                    }
                }
            }
        }
    } catch (const fs::filesystem_error& e) {
        // Ignore permission errors or other filesystem exceptions
        std::cerr << "Warning: Could not scan directory " << dir_path << ": " << e.what() << std::endl;
    }
}

bool SourceScanner::should_exclude(const fs::path& path) const {
    std::string filename = path.filename().string();
    
    // Check if it's a hidden file or directory
    if (!filename.empty() && filename[0] == '.') {
        return true;
    }
    
    // Check exclude directories
    if (fs::is_directory(path)) {
        if (exclude_dirs_.find(filename) != exclude_dirs_.end()) {
            return true;
        }
    }
    
    // Check exclude patterns
    if (exclude_patterns_.find(filename) != exclude_patterns_.end()) {
        return true;
    }
    
    return false;
}

bool SourceScanner::is_source_file(const fs::path& path) const {
    std::string ext = path.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    
    return ext == ".cpp" || ext == ".cc" || ext == ".cxx" || ext == ".c";
}

bool SourceScanner::is_header_file(const fs::path& path) const {
    std::string ext = path.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    
    return ext == ".h" || ext == ".hpp" || ext == ".hh" || ext == ".hxx";
}

const std::vector<std::string>& SourceScanner::get_source_files() const {
    return source_files_;
}

const std::vector<std::string>& SourceScanner::get_header_files() const {
    return header_files_;
}

const std::vector<std::string>& SourceScanner::get_include_directories() const {
    return include_dirs_;
}

void SourceScanner::add_exclude_directory(const std::string& dir) {
    exclude_dirs_.insert(dir);
}

void SourceScanner::add_exclude_pattern(const std::string& pattern) {
    exclude_patterns_.insert(pattern);
}
