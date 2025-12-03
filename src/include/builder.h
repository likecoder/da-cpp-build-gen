#ifndef BUILDER_H
#define BUILDER_H

#include <string>
#include <vector>
#include <filesystem>
#include "project_config.h"
#include "file_scanner.h"

namespace fs = std::filesystem;

// 抽象生成器基类 - 策略模式
class Builder {
public:
    Builder(const ProjectConfig& config, const FileScanner& scanner);
    virtual ~Builder() = default;
    
    // 纯虚函数：生成构建文件
    virtual bool generate(const fs::path& output_path = ".") = 0;
    
    // 获取生成器类型名称
    virtual std::string get_type() const = 0;
    
protected:
    const ProjectConfig& config_;
    const FileScanner& scanner_;
    
    // 辅助函数：将路径转换为相对路径
    fs::path to_relative_path(const fs::path& path, const fs::path& base = ".") const;
    
    // 辅助函数：将字符串列表连接为单个字符串
    std::string join_strings(const std::vector<std::string>& strings, const std::string& separator = " ") const;
    
    // 辅助函数：获取目标文件名
    virtual std::string get_target_filename() const = 0;
    
    // 辅助函数：写入文件内容
    bool write_file(const fs::path& path, const std::string& content) const;
};

// Makefile生成器类
class MakefileBuilder : public Builder {
public:
    MakefileBuilder(const ProjectConfig& config, const FileScanner& scanner);
    
    bool generate(const fs::path& output_path = ".") override;
    std::string get_type() const override;
    
private:
    std::string get_target_filename() const override;
    
    // 生成Makefile内容
    std::string generate_makefile_content() const;
    
    // 生成自动依赖追踪规则
    std::string generate_dependency_rules() const;
    
    // 生成目标规则
    std::string generate_target_rules() const;
    
    // 生成清理规则
    std::string generate_clean_rules() const;
};

// CMakeLists生成器类
class CMakeBuilder : public Builder {
public:
    CMakeBuilder(const ProjectConfig& config, const FileScanner& scanner);
    
    bool generate(const fs::path& output_path = ".") override;
    std::string get_type() const override;
    
private:
    std::string get_target_filename() const override;
    
    // 生成CMakeLists.txt内容
    std::string generate_cmake_content() const;
    
    // 生成项目基本信息
    std::string generate_project_info() const;
    
    // 生成源文件和包含目录配置
    std::string generate_source_config() const;
    
    // 生成目标配置
    std::string generate_target_config() const;
    
    // 生成依赖库配置
    std::string generate_dependency_config() const;
    
    // 生成安装规则
    std::string generate_install_rules() const;
};

// 构建器工厂类
class BuilderFactory {
public:
    enum class BuilderType {
        MAKEFILE,
        CMAKE
    };
    
    static std::unique_ptr<Builder> create_builder(BuilderType type, 
                                                  const ProjectConfig& config, 
                                                  const FileScanner& scanner);
    
    static BuilderType parse_builder_type(const std::string& type_str);
};

#endif // BUILDER_H
