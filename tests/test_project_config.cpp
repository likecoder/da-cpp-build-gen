#include <iostream>
#include <cassert>
#include "project_config.h"

void test_project_config_defaults() {
    std::cout << "Testing ProjectConfig default values..." << std::endl;
    
    ProjectConfig config;
    
    // 测试默认配置
    assert(config.get_project_name() == "my_project");
    assert(config.get_target_type() == ProjectConfig::TargetType::EXECUTABLE);
    assert(config.get_cpp_standard() == ProjectConfig::CppStandard::CPP17);
    assert(config.get_build_mode() == ProjectConfig::BuildMode::DEBUG);
    
    std::cout << "✓ Default project name: " << config.get_project_name() << std::endl;
    std::cout << "✓ Default target type: executable" << std::endl;
    std::cout << "✓ Default C++ standard: C++17" << std::endl;
    std::cout << "✓ Default build mode: debug" << std::endl;
}

void test_project_config_setters() {
    std::cout << "Testing ProjectConfig setters..." << std::endl;
    
    ProjectConfig config;
    
    // 测试设置项目名称
    config.set_project_name("test_project");
    assert(config.get_project_name() == "test_project");
    std::cout << "✓ Project name set correctly" << std::endl;
    
    // 测试设置目标类型
    config.set_target_type(ProjectConfig::TargetType::STATIC_LIBRARY);
    assert(config.get_target_type() == ProjectConfig::TargetType::STATIC_LIBRARY);
    std::cout << "✓ Target type set to static library" << std::endl;
    
    // 测试设置C++标准
    config.set_cpp_standard(ProjectConfig::CppStandard::CPP20);
    assert(config.get_cpp_standard() == ProjectConfig::CppStandard::CPP20);
    std::cout << "✓ C++ standard set to C++20" << std::endl;
    
    // 测试设置构建模式
    config.set_build_mode(ProjectConfig::BuildMode::RELEASE);
    assert(config.get_build_mode() == ProjectConfig::BuildMode::RELEASE);
    std::cout << "✓ Build mode set to release" << std::endl;
}

void test_project_config_dependencies() {
    std::cout << "Testing ProjectConfig dependencies..." << std::endl;
    
    ProjectConfig config;
    
    // 测试添加依赖
    config.add_dependency("boost");
    config.add_dependency("opencv");
    
    auto dependencies = config.get_dependencies();
    assert(dependencies.size() == 2);
    assert(dependencies[0] == "boost");
    assert(dependencies[1] == "opencv");
    
    std::cout << "✓ Added " << dependencies.size() << " dependencies" << std::endl;
    
    // 测试清空依赖
    config.clear_dependencies();
    assert(config.get_dependencies().empty());
    std::cout << "✓ Cleared all dependencies" << std::endl;
}

void test_project_config_flags() {
    std::cout << "Testing ProjectConfig compiler/linker flags..." << std::endl;
    
    ProjectConfig config;
    
    // 测试调试模式标志
    config.set_build_mode(ProjectConfig::BuildMode::DEBUG);
    std::string debug_flags = config.get_compiler_flags();
    assert(debug_flags.find("-g") != std::string::npos);
    std::cout << "✓ Debug mode includes debug symbols" << std::endl;
    
    // 测试发布模式标志
    config.set_build_mode(ProjectConfig::BuildMode::RELEASE);
    std::string release_flags = config.get_compiler_flags();
    assert(release_flags.find("-O3") != std::string::npos);
    std::cout << "✓ Release mode includes optimizations" << std::endl;
}

int main() {
    try {
        test_project_config_defaults();
        test_project_config_setters();
        test_project_config_dependencies();
        test_project_config_flags();
        
        std::cout << "\nAll ProjectConfig tests passed! ✓" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\nTest failed: " << e.what() << std::endl;
        return 1;
    }
}
