#include "file_scanner.h"
#include <algorithm>
#include <cctype>

FileScanner::FileScanner() {
    initialize_defaults();
}

void FileScanner::initialize_defaults() {
    // 默认排除的目录
    excluded_directories_ = {
        "build", "build-*", "out", "bin", "obj", ".git", ".svn", ".hg",
        "CMakeFiles", "__pycache__", "node_modules"
    };
    
    // 默认排除的文件扩展名
    excluded_extensions_ = {".o", ".obj", ".exe", ".dll", ".so", ".a", ".lib", ".dylib"};
    
    // 默认的源文件扩展名
    source_extensions_ = {".cpp", ".cxx", ".cc", ".c", ".C", ".CPP", ".CXX", ".CC"};
    
    // 默认的头文件扩展名
    header_extensions_ = {".h", ".hpp", ".hxx", ".hh", ".H", ".HPP", ".HXX", ".HH"};
}

void FileScanner::scan_directory(const fs::path& directory) {
    if (!fs::exists(directory) || !fs::is_directory(directory)) {
        return;
    }
    
    fs::recursive_directory_iterator it(directory);
    for (auto& entry : it) {
        const auto& path = entry.path();
        
        if (fs::is_directory(path)) {
            if (should_exclude_directory(path)) {
                // 跳过整个目录
                it.disable_recursion_pending();
            }
            continue;
        }
        
        if (fs::is_regular_file(path) && should_include_file(path)) {
            const auto& ext = path.extension().string();
            
            if (source_extensions_.count(ext)) {
                source_files_.push_back(path);
            } else if (header_extensions_.count(ext)) {
                header_files_.push_back(path);
            }
        }
    }
}

bool FileScanner::should_include_file(const fs::path& file) const {
    const auto& filename = file.filename().string();
    const auto& ext = file.extension().string();
    
    // 检查文件扩展名是否被排除
    if (excluded_extensions_.count(ext)) {
        return false;
    }
    
    // 检查是否是隐藏文件
    if (!filename.empty() && filename[0] == '.') {
        return false;
    }
    
    return true;
}

bool FileScanner::should_exclude_directory(const fs::path& dir) const {
    const auto& dirname = dir.filename().string();
    
    // 检查是否是隐藏目录
    if (!dirname.empty() && dirname[0] == '.') {
        return true;
    }
    
    // 检查是否在排除列表中
    if (excluded_directories_.count(dirname)) {
        return true;
    }
    
    // 检查通配符匹配（如 build-*）
    for (const auto& pattern : excluded_directories_) {
        if (pattern.back() == '*') {
            std::string prefix = pattern.substr(0, pattern.size() - 1);
            if (dirname.find(prefix) == 0) {
                return true;
            }
        }
    }
    
    return false;
}

const std::vector<fs::path>& FileScanner::get_source_files() const {
    return source_files_;
}

const std::vector<fs::path>& FileScanner::get_header_files() const {
    return header_files_;
}

std::vector<fs::path> FileScanner::get_include_directories() const {
    std::unordered_set<fs::path> include_dirs;
    
    // 从所有头文件路径提取包含目录
    for (const auto& header : header_files_) {
        if (!header.has_parent_path()) {
            continue;
        }
        include_dirs.insert(header.parent_path());
    }
    
    // 从所有源文件路径提取包含目录
    for (const auto& source : source_files_) {
        if (!source.has_parent_path()) {
            continue;
        }
        include_dirs.insert(source.parent_path());
    }
    
    return std::vector<fs::path>(include_dirs.begin(), include_dirs.end());
}

void FileScanner::add_excluded_directory(const fs::path& dir) {
    excluded_directories_.insert(dir.filename().string());
}

void FileScanner::add_excluded_extension(const std::string& ext) {
    excluded_extensions_.insert(ext);
}

void FileScanner::set_source_extensions(const std::vector<std::string>& exts) {
    source_extensions_.clear();
    for (const auto& ext : exts) {
        source_extensions_.insert(ext);
    }
}

void FileScanner::set_header_extensions(const std::vector<std::string>& exts) {
    header_extensions_.clear();
    for (const auto& ext : exts) {
        header_extensions_.insert(ext);
    }
}
