#include <iostream>
#include <memory>
#include "CommandLineParser.h"
#include "SourceScanner.h"
#include "ProjectInitializer.h"
#include "Builder.h"
#include "MakefileBuilder.h"
#include "CMakeBuilder.h"

int main(int argc, char* argv[]) {
    try {
        CommandLineParser parser(argc, argv);
        CommandLineOptions options = parser.parse();
        
        if (options.help) {
            parser.print_help();
            return 0;
        }
        
        if (options.version) {
            parser.print_version();
            return 0;
        }
        
        if (options.command == "init") {
            ProjectInitializer initializer;
            std::cout << "Initializing project '" << options.project_name << "'...\n";
            
            if (initializer.initialize(options.project_name)) {
                std::cout << "Project initialized successfully!\n";
                std::cout << "Directory structure created at: ./" << options.project_name << "\n";
            } else {
                std::cerr << "Error: Failed to initialize project. Directory may already exist.\n";
                return 1;
            }
            
            return 0;
        }
        
        // Generate build files
        std::cout << "Scanning source files...\n";
        SourceScanner scanner;
        scanner.scan();
        
        const auto& source_files = scanner.get_source_files();
        const auto& include_dirs = scanner.get_include_directories();
        
        if (source_files.empty()) {
            std::cerr << "Error: No source files found in current directory.\n";
            return 1;
        }
        
        std::cout << "Found " << source_files.size() << " source file(s)\n";
        std::cout << "Found " << include_dirs.size() << " include directory(ies)\n";
        
        // Create project config
        ProjectConfig config;
        config.project_name = options.project_name;
        config.cpp_standard = options.cpp_standard;
        config.build_type = options.build_type;
        config.target_type = options.target_type;
        config.include_dirs = include_dirs;
        config.source_files = source_files;
        config.libraries = options.libraries;
        config.link_flags = options.link_flags;
        
        // Add user-specified include directories
        for (const auto& dir : options.include_dirs) {
            config.include_dirs.push_back(dir);
        }
        
        // Create builder
        std::unique_ptr<Builder> builder;
        if (options.generator_type == "makefile") {
            builder = std::make_unique<MakefileBuilder>();
            std::cout << "Generating Makefile...\n";
        } else {
            builder = std::make_unique<CMakeBuilder>();
            std::cout << "Generating CMakeLists.txt...\n";
        }
        
        // Generate build file
        builder->generate(config);
        
        std::cout << "Build files generated successfully!\n";
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Error: Unknown error occurred.\n";
        return 1;
    }
    
    return 0;
}
