#include <gtest/gtest.h>
#include "Builder.h"
#include "MakefileBuilder.h"
#include "CMakeBuilder.h"
#include "SourceScanner.h"
#include "ProjectInitializer.h"

TEST(SourceScannerTest, ScanDirectory) {
    SourceScanner scanner;
    scanner.scan(".");
    
    // Check that we found some source files
    const auto& source_files = scanner.get_source_files();
    EXPECT_GT(source_files.size(), 0);
    
    // Check that main.cpp is found
    bool main_found = false;
    for (const auto& file : source_files) {
        if (file.find("main.cpp") != std::string::npos) {
            main_found = true;
            break;
        }
    }
    EXPECT_TRUE(main_found);
}

TEST(ProjectInitializerTest, CreateProject) {
    ProjectInitializer initializer;
    std::string project_name = "TestProject";
    
    // Clean up if exists
    std::filesystem::remove_all(project_name);
    
    // Create project
    bool result = initializer.initialize(project_name);
    EXPECT_TRUE(result);
    
    // Check directory structure
    EXPECT_TRUE(std::filesystem::exists(project_name));
    EXPECT_TRUE(std::filesystem::exists(project_name + "/src"));
    EXPECT_TRUE(std::filesystem::exists(project_name + "/include"));
    EXPECT_TRUE(std::filesystem::exists(project_name + "/tests"));
    EXPECT_TRUE(std::filesystem::exists(project_name + "/build"));
    
    // Check files
    EXPECT_TRUE(std::filesystem::exists(project_name + "/src/main.cpp"));
    EXPECT_TRUE(std::filesystem::exists(project_name + "/include/" + project_name + ".h"));
    EXPECT_TRUE(std::filesystem::exists(project_name + "/.gitignore"));
    EXPECT_TRUE(std::filesystem::exists(project_name + "/README.md"));
    
    // Clean up
    std::filesystem::remove_all(project_name);
}

TEST(MakefileBuilderTest, GenerateMakefile) {
    MakefileBuilder builder;
    ProjectConfig config;
    config.project_name = "TestProject";
    config.cpp_standard = "17";
    config.build_type = "Release";
    config.target_type = "executable";
    config.source_files = {"src/main.cpp"};
    config.include_dirs = {"src", "include"};
    config.libraries = {"pthread"};
    
    // Generate Makefile
    builder.generate(config);
    
    // Check that Makefile was created
    EXPECT_TRUE(std::filesystem::exists("Makefile"));
    
    // Clean up
    std::filesystem::remove("Makefile");
}

TEST(CMakeBuilderTest, GenerateCMakeLists) {
    CMakeBuilder builder;
    ProjectConfig config;
    config.project_name = "TestProject";
    config.cpp_standard = "17";
    config.build_type = "Release";
    config.target_type = "executable";
    config.source_files = {"src/main.cpp"};
    config.include_dirs = {"src", "include"};
    config.libraries = {"pthread"};
    
    // Generate CMakeLists.txt
    builder.generate(config);
    
    // Check that CMakeLists.txt was created
    EXPECT_TRUE(std::filesystem::exists("CMakeLists.txt"));
    
    // Clean up - we need to restore the original CMakeLists.txt
    std::filesystem::remove("CMakeLists.txt");
    std::ifstream original("CMakeLists.txt.original");
    std::ofstream restored("CMakeLists.txt");
    restored << original.rdbuf();
    std::filesystem::remove("CMakeLists.txt.original");
}

int main(int argc, char** argv) {
    // Save original CMakeLists.txt
    std::filesystem::copy("CMakeLists.txt", "CMakeLists.txt.original", 
                         std::filesystem::copy_options::overwrite_existing);
    
    ::testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();
    
    return result;
}
