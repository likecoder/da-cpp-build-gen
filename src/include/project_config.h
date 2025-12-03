#ifndef PROJECT_CONFIG_H
#define PROJECT_CONFIG_H

#include <string>
#include <vector>
#include <filesystem>

namespace fs = std::filesystem;

// 构建目标类型
enum class TargetType {
    EXECUTABLE,  // 可执行文件
    STATIC_LIB,  // 静态库
    SHARED_LIB   // 共享库
};

// 构建模式
enum class BuildMode {
    DEBUG,    // 调试模式
    RELEASE,  // 发布模式
    RELWITHDEBINFO  // 带调试信息的发布模式
};

// C++标准版本
enum class CppStandard {
    CPP11, CPP14, CPP17, CPP20, CPP23
};

class ProjectConfig {
public:
    ProjectConfig();
    
    // 设置项目名称
    void set_project_name(const std::string& name);
    std::string get_project_name() const;
    
    // 设置目标类型
    void set_target_type(TargetType type);
    TargetType get_target_type() const;
    std::string get_target_type_string() const;
    
    // 设置构建模式
    void set_build_mode(BuildMode mode);
    BuildMode get_build_mode() const;
    std::string get_build_mode_string() const;
    
    // 设置C++标准
    void set_cpp_standard(CppStandard standard);
    CppStandard get_cpp_standard() const;
    std::string get_cpp_standard_string() const;
    
    // 设置输出目录
    void set_output_directory(const fs::path& dir);
    fs::path get_output_directory() const;
    
    // 设置源文件目录
    void set_source_directory(const fs::path& dir);
    fs::path get_source_directory() const;
    
    // 设置头文件目录
    void set_include_directory(const fs::path& dir);
    fs::path get_include_directory() const;
    
    // 添加依赖库
    void add_dependency(const std::string& dep);
    const std::vector<std::string>& get_dependencies() const;
    
    // 添加包含目录
    void add_include_dir(const fs::path& dir);
    const std::vector<fs::path>& get_include_dirs() const;
    
    // 添加编译选项
    void add_compile_option(const std::string& option);
    const std::vector<std::string>& get_compile_options() const;
    
    // 添加链接选项
    void add_link_option(const std::string& option);
    const std::vector<std::string>& get_link_options() const;
    
    // 获取编译器标志
    std::vector<std::string> get_compiler_flags() const;
    
    // 获取链接器标志
    std::vector<std::string> get_linker_flags() const;
    
    // 验证配置是否有效
    bool is_valid() const;
    
    // 重置为默认配置
    void reset_to_defaults();
    
private:
    std::string project_name_;
    TargetType target_type_;
    BuildMode build_mode_;
    CppStandard cpp_standard_;
    fs::path output_directory_;
    fs::path source_directory_;
    fs::path include_directory_;
    std::vector<std::string> dependencies_;
    std::vector<fs::path> include_dirs_;
    std::vector<std::string> compile_options_;
    std::vector<std::string> link_options_;
    
    // 初始化默认配置
    void initialize_defaults();
    
    // 获取默认编译器标志
    std::vector<std::string> get_default_compiler_flags() const;
    
    // 获取默认链接器标志
    std::vector<std::string> get_default_linker_flags() const;
};

#endif // PROJECT_CONFIG_H
