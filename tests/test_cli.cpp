#include <iostream>
#include <cassert>
#include "cli.h"

void test_cli_result() {
    std::cout << "Testing CLIResult..." << std::endl;
    
    CLIResult result;
    result.command = CLIResult::Command::GENERATE;
    result.builder_type = "makefile";
    result.project_directory = ".";
    result.verbose = true;
    
    assert(result.command == CLIResult::Command::GENERATE);
    assert(result.builder_type == "makefile");
    assert(result.project_directory == ".");
    assert(result.verbose == true);
    
    std::cout << "✓ CLIResult struct works correctly" << std::endl;
}

void test_cli_parse_basic() {
    std::cout << "Testing CLI basic parsing..." << std::endl;
    
    // 测试帮助命令
    const char* argv1[] = {"cpp-build-gen", "--help"};
    CLIResult result1 = CLI::parse(2, const_cast<char**>(argv1));
    assert(result1.command == CLIResult::Command::HELP);
    std::cout << "✓ Help command parsed correctly" << std::endl;
    
    // 测试版本命令
    const char* argv2[] = {"cpp-build-gen", "--version"};
    CLIResult result2 = CLI::parse(2, const_cast<char**>(argv2));
    assert(result2.command == CLIResult::Command::VERSION);
    std::cout << "✓ Version command parsed correctly" << std::endl;
    
    // 测试初始化命令
    const char* argv3[] = {"cpp-build-gen", "init", "my_project"};
    CLIResult result3 = CLI::parse(3, const_cast<char**>(argv3));
    assert(result3.command == CLIResult::Command::INIT);
    assert(result3.project_directory == "my_project");
    std::cout << "✓ Init command parsed correctly" << std::endl;
}

void test_cli_parse_generate() {
    std::cout << "Testing CLI generate command parsing..." << std::endl;
    
    // 测试基本生成命令
    const char* argv1[] = {"cpp-build-gen", "generate", "--builder", "makefile"};
    CLIResult result1 = CLI::parse(4, const_cast<char**>(argv1));
    assert(result1.command == CLIResult::Command::GENERATE);
    assert(result1.builder_type == "makefile");
    std::cout << "✓ Basic generate command parsed correctly" << std::endl;
    
    // 测试带项目目录的生成命令
    const char* argv2[] = {"cpp-build-gen", "generate", "--builder", "cmake", "--directory", "./test"};
    CLIResult result2 = CLI::parse(6, const_cast<char**>(argv2));
    assert(result2.command == CLIResult::Command::GENERATE);
    assert(result2.builder_type == "cmake");
    assert(result2.project_directory == "./test");
    std::cout << "✓ Generate command with directory parsed correctly" << std::endl;
    
    // 测试详细模式
    const char* argv3[] = {"cpp-build-gen", "generate", "--builder", "makefile", "--verbose"};
    CLIResult result3 = CLI::parse(5, const_cast<char**>(argv3));
    assert(result3.verbose == true);
    std::cout << "✓ Verbose mode parsed correctly" << std::endl;
}

void test_cli_parse_config() {
    std::cout << "Testing CLI config parsing..." << std::endl;
    
    // 测试项目名称
    const char* argv1[] = {"cpp-build-gen", "generate", "--builder", "makefile", "--name", "my_app"};
    CLIResult result1 = CLI::parse(7, const_cast<char**>(argv1));
    assert(result1.config.get_project_name() == "my_app");
    std::cout << "✓ Project name parsed correctly" << std::endl;
    
    // 测试C++标准
    const char* argv2[] = {"cpp-build-gen", "generate", "--builder", "makefile", "--std", "c++20"};
    CLIResult result2 = CLI::parse(7, const_cast<char**>(argv2));
    assert(result2.config.get_cpp_standard() == ProjectConfig::CppStandard::CPP20);
    std::cout << "✓ C++ standard parsed correctly" << std::endl;
    
    // 测试构建模式
    const char* argv3[] = {"cpp-build-gen", "generate", "--builder", "makefile", "--mode", "release"};
    CLIResult result3 = CLI::parse(7, const_cast<char**>(argv3));
    assert(result3.config.get_build_mode() == ProjectConfig::BuildMode::RELEASE);
    std::cout << "✓ Build mode parsed correctly" << std::endl;
    
    // 测试目标类型
    const char* argv4[] = {"cpp-build-gen", "generate", "--builder", "makefile", "--target", "library"};
    CLIResult result4 = CLI::parse(7, const_cast<char**>(argv4));
    assert(result4.config.get_target_type() == ProjectConfig::TargetType::STATIC_LIBRARY);
    std::cout << "✓ Target type parsed correctly" << std::endl;
}

int main() {
    try {
        test_cli_result();
        test_cli_parse_basic();
        test_cli_parse_generate();
        test_cli_parse_config();
        
        std::cout << "\nAll CLI tests passed! ✓" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\nTest failed: " << e.what() << std::endl;
        return 1;
    }
}
