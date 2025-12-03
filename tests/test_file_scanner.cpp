#include <iostream>
#include <filesystem>
#include <cassert>
#include "file_scanner.h"

namespace fs = std::filesystem;

void test_file_scanner_basic() {
    std::cout << "Testing FileScanner basic functionality..." << std::endl;
    
    FileScanner scanner;
    
    // 测试默认排除规则
    assert(scanner.get_excluded_directories().size() > 0);
    assert(scanner.get_excluded_extensions().size() > 0);
    
    std::cout << "✓ Default exclusion rules initialized correctly" << std::endl;
}

void test_file_scanning() {
    std::cout << "Testing file scanning functionality..." << std::endl;
    
    FileScanner scanner;
    
    // 扫描当前测试目录
    fs::path test_dir = fs::current_path();
    scanner.scan_directory(test_dir);
    
    // 应该找到测试源文件
    auto source_files = scanner.get_source_files();
    bool found_test_file = false;
    for (const auto& file : source_files) {
        if (file.filename() == "test_file_scanner.cpp") {
            found_test_file = true;
            break;
        }
    }
    assert(found_test_file);
    
    std::cout << "✓ Found " << source_files.size() << " source files" << std::endl;
    std::cout << "✓ Found test_file_scanner.cpp" << std::endl;
    
    // 应该找到头文件
    auto header_files = scanner.get_header_files();
    std::cout << "✓ Found " << header_files.size() << " header files" << std::endl;
    
    // 应该找到包含目录
    auto include_dirs = scanner.get_include_directories();
    std::cout << "✓ Found " << include_dirs.size() << " include directories" << std::endl;
}

void test_file_filtering() {
    std::cout << "Testing file filtering functionality..." << std::endl;
    
    FileScanner scanner;
    
    // 测试源文件过滤
    assert(scanner.is_source_file("main.cpp"));
    assert(scanner.is_source_file("test.cc"));
    assert(!scanner.is_source_file("header.h"));
    assert(!scanner.is_source_file("document.txt"));
    
    std::cout << "✓ Source file filtering works correctly" << std::endl;
    
    // 测试头文件过滤
    assert(scanner.is_header_file("header.h"));
    assert(scanner.is_header_file("config.hpp"));
    assert(!scanner.is_header_file("main.cpp"));
    assert(!scanner.is_header_file("image.jpg"));
    
    std::cout << "✓ Header file filtering works correctly" << std::endl;
}

int main() {
    try {
        test_file_scanner_basic();
        test_file_scanning();
        test_file_filtering();
        
        std::cout << "\nAll FileScanner tests passed! ✓" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\nTest failed: " << e.what() << std::endl;
        return 1;
    }
}
