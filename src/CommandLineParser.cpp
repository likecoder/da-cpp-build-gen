#include "CommandLineParser.h"
#include <iostream>
#include <algorithm>
#include <cstring>

CommandLineParser::CommandLineParser(int argc, char* argv[]) : argc_(argc), argv_(argv) {
    if (argc > 0) {
        program_name_ = argv[0];
        // Remove path from program name
        size_t pos = program_name_.find_last_of("/\\");
        if (pos != std::string::npos) {
            program_name_ = program_name_.substr(pos + 1);
        }
    }
}

CommandLineOptions CommandLineParser::parse() {
    CommandLineOptions options;
    
    for (int i = 1; i < argc_; ++i) {
        std::string arg = argv_[i];
        
        if (arg == "--help" || arg == "-h") {
            options.help = true;
            return options;
        } else if (arg == "--version" || arg == "-v") {
            options.version = true;
            return options;
        } else if (arg == "init" || arg == "initialize") {
            options.command = "init";
            if (i + 1 < argc_) {
                options.project_name = argv_[++i];
            }
        } else if (arg == "--generator" || arg == "-g") {
            if (i + 1 < argc_) {
                options.generator_type = argv_[++i];
                std::transform(options.generator_type.begin(), options.generator_type.end(), 
                              options.generator_type.begin(), ::tolower);
            }
        } else if (arg == "--project-name" || arg == "-p") {
            if (i + 1 < argc_) {
                options.project_name = argv_[++i];
            }
        } else if (arg == "--std" || arg == "-s") {
            if (i + 1 < argc_) {
                options.cpp_standard = argv_[++i];
            }
        } else if (arg == "--build-type" || arg == "-b") {
            if (i + 1 < argc_) {
                options.build_type = argv_[++i];
                std::transform(options.build_type.begin(), options.build_type.end(), 
                              options.build_type.begin(), ::toupper);
            }
        } else if (arg == "--target-type" || arg == "-t") {
            if (i + 1 < argc_) {
                options.target_type = argv_[++i];
                std::transform(options.target_type.begin(), options.target_type.end(), 
                              options.target_type.begin(), ::tolower);
            }
        } else if (arg == "--include" || arg == "-I") {
            if (i + 1 < argc_) {
                options.include_dirs.push_back(argv_[++i]);
            }
        } else if (arg == "--library" || arg == "-l") {
            if (i + 1 < argc_) {
                options.libraries.push_back(argv_[++i]);
            }
        } else if (arg == "--link-flag" || arg == "-L") {
            if (i + 1 < argc_) {
                options.link_flags.push_back(argv_[++i]);
            }
        }
    }
    
    validate_options(options);
    return options;
}

void CommandLineParser::validate_options(CommandLineOptions& options) const {
    // Validate generator type
    if (options.generator_type != "cmake" && options.generator_type != "makefile") {
        std::cerr << "Warning: Unknown generator type '" << options.generator_type 
                  << "', using 'cmake' instead." << std::endl;
        options.generator_type = "cmake";
    }
    
    // Validate build type
    if (options.build_type != "DEBUG" && options.build_type != "RELEASE") {
        std::cerr << "Warning: Unknown build type '" << options.build_type 
                  << "', using 'RELEASE' instead." << std::endl;
        options.build_type = "RELEASE";
    }
    
    // Validate target type
    if (options.target_type != "executable" && options.target_type != "static_library") {
        std::cerr << "Warning: Unknown target type '" << options.target_type 
                  << "', using 'executable' instead." << std::endl;
        options.target_type = "executable";
    }
}

void CommandLineParser::print_help() const {
    std::cout << "Usage: " << program_name_ << " [COMMAND] [OPTIONS]\n\n";
    std::cout << "Commands:\n";
    std::cout << "  init|initialize [PROJECT_NAME]    Initialize a new C++ project\n";
    std::cout << "  generate                          Generate build files (default)\n\n";
    std::cout << "Options:\n";
    std::cout << "  -h, --help                        Show this help message\n";
    std::cout << "  -v, --version                     Show version information\n";
    std::cout << "  -g, --generator TYPE              Build system generator (cmake or makefile)\n";
    std::cout << "  -p, --project-name NAME           Project name\n";
    std::cout << "  -s, --std VERSION                 C++ standard version (17, 20, 23)\n";
    std::cout << "  -b, --build-type TYPE             Build type (Debug or Release)\n";
    std::cout << "  -t, --target-type TYPE            Target type (executable or static_library)\n";
    std::cout << "  -I, --include DIR                 Add include directory\n";
    std::cout << "  -l, --library LIB                 Add library to link\n";
    std::cout << "  -L, --link-flag FLAG              Add linker flag\n\n";
    std::cout << "Examples:\n";
    std::cout << "  " << program_name_ << " init MyProject\n";
    std::cout << "  " << program_name_ << " -g makefile -s 20 -b Debug\n";
    std::cout << "  " << program_name_ << " -l pthread -I /usr/local/include\n";
}

void CommandLineParser::print_version() const {
    std::cout << program_name_ << " version 1.0.0\n";
    std::cout << "A C++ build file generator supporting Makefile and CMake.\n";
}
