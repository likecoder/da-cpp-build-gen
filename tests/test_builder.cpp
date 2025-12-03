#include <iostream>
#include <filesystem>
#include <cassert>
#include "builder.h"
#include "project_config.h"
#include "file_scanner.h"

namespace fs = std::filesystem;

void test_builder_factory() {
    std::cout << "Testing BuilderFactory..." << std::endl;
    
    ProjectConfig config;
    FileScanner scanner;
    
    // 测试创建Makefile构建器
    std::unique_ptr<Builder> makefile_builder = BuilderFactory::create_builder(
        BuilderFactory::BuilderType::MAKEFILE, config, scanner);
    assert(makefile_builder != nullptr);
    assert(makefile_builder->get_type() == "Makefile");
    std::cout << "✓ Created Makefile builder" << std::endl;
    
    // 测试创建CMake构建器
    std::unique_ptr<Builder> cmake_builder = BuilderFactory::create_builder(
        BuilderFactory::BuilderType::CMAKE, config, scanner);
    assert(cmake_builder != nullptr);
    assert(cmake_builder->get_type() == "CMakeLists.txt");
    std::cout << "✓ Created CMake builder" << std::endl;
    
    // 测试解析构建器类型
    assert(BuilderFactory::parse_builder_type("makefile") == BuilderFactory::BuilderType::MAKEFILE);
    assert(BuilderFactory::parse_builder_type("cmake") == BuilderFactory::BuilderType::CMAKE);
    assert(BuilderFactory::parse_builder_type("Makefile") == BuilderFactory::BuilderType::MAKEFILE);
    assert(BuilderFactory::parse_builder_type("CMake") == BuilderFactory::BuilderType::CMAKE);
    std::cout << "✓ Builder type parsing works correctly" << std::endl;
}

void test_builder_utility_methods() {
    std::cout << "Testing Builder utility methods..." << std::endl;
    
    ProjectConfig config;
    FileScanner scanner;
    
    // 创建一个测试构建器
    std::unique_ptr<Builder> builder = BuilderFactory::create_builder(
        BuilderFactory::BuilderType::MAKEFILE, config, scanner);
    
    // 测试路径转换
    fs::path path = "src/source/main.cpp";
    std::string makefile_path = builder->to_makefile_path(path);
    assert(makefile_path == "src/source/main.cpp");
    std::cout << "✓ Path conversion works correctly" << std::endl;
    
    // 测试字符串连接
    std::vector<std::string> strings = {"a", "b", "c"};
    std::string joined = builder->join(strings, ", ");
    assert(joined == "a, b, c");
    std::cout << "✓ String joining works correctly" << std::endl;
}

void test_builder_generation() {
    std::cout << "Testing Builder file generation..." << std::endl;
    
    ProjectConfig config;
    FileScanner scanner;
    
    // 创建临时目录
    fs::path temp_dir = fs::temp_directory_path() / "cpp_build_gen_test";
    fs::create_directories(temp_dir);
    
    try {
        // 测试Makefile生成
        std::unique_ptr<Builder> makefile_builder = BuilderFactory::create_builder(
            BuilderFactory::BuilderType::MAKEFILE, config, scanner);
        bool makefile_success = makefile_builder->generate(temp_dir);
        assert(makefile_success);
        assert(fs::exists(temp_dir / "Makefile"));
        std::cout << "✓ Makefile generated successfully" << std::endl;
        
        // 测试CMake生成
        std::unique_ptr<Builder> cmake_builder = BuilderFactory::create_builder(
            BuilderFactory::BuilderType::CMAKE, config, scanner);
        bool cmake_success = cmake_builder->generate(temp_dir);
        assert(cmake_success);
        assert(fs::exists(temp_dir / "CMakeLists.txt"));
        std::cout << "✓ CMakeLists.txt generated successfully" << std::endl;
        
    } catch (...) {
        // 清理临时目录
        fs::remove_all(temp_dir);
        throw;
    }
    
    // 清理临时目录
    fs::remove_all(temp_dir);
}

int main() {
    try {
        test_builder_factory();
        test_builder_utility_methods();
        test_builder_generation();
        
        std::cout << "\nAll Builder tests passed! ✓" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\nTest failed: " << e.what() << std::endl;
        return 1;
    }
}
