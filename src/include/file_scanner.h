#ifndef FILE_SCANNER_H
#define FILE_SCANNER_H

#include <vector>
#include <string>
#include <filesystem>
#include <unordered_set>

namespace fs = std::filesystem;

class FileScanner {
public:
    FileScanner();
    
    // 递归扫描目录，收集源文件和头文件
    void scan_directory(const fs::path& directory);
    
    // 获取收集到的源文件列表
    const std::vector<fs::path>& get_source_files() const;
    
    // 获取收集到的头文件列表
    const std::vector<fs::path>& get_header_files() const;
    
    // 获取所有唯一的包含目录
    std::vector<fs::path> get_include_directories() const;
    
    // 添加要排除的目录
    void add_excluded_directory(const fs::path& dir);
    
    // 添加要排除的文件扩展名
    void add_excluded_extension(const std::string& ext);
    
    // 设置要包含的源文件扩展名
    void set_source_extensions(const std::vector<std::string>& exts);
    
    // 设置要包含的头文件扩展名
    void set_header_extensions(const std::vector<std::string>& exts);
    
private:
    std::vector<fs::path> source_files_;
    std::vector<fs::path> header_files_;
    std::unordered_set<std::string> excluded_directories_;
    std::unordered_set<std::string> excluded_extensions_;
    std::unordered_set<std::string> source_extensions_;
    std::unordered_set<std::string> header_extensions_;
    
    // 检查文件是否应该被包含
    bool should_include_file(const fs::path& file) const;
    
    // 检查目录是否应该被排除
    bool should_exclude_directory(const fs::path& dir) const;
    
    // 初始化默认配置
    void initialize_defaults();
};

#endif // FILE_SCANNER_H
