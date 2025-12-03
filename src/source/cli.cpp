#include "cli.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
#include <algorithm>
#include <filesystem>

namespace fs = std::filesystem;

CLIResult CLI::parse(int argc, char* argv[]) {
    CLIResult result;
    
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            result.command = CLIResult::Command::HELP;
            return result;
        } else if (arg == "-v" || arg == "--version") {
            result.command = CLIResult::Command::VERSION;
            return result;
        } else if (arg == "-i" || arg == "--init") {
            result.command = CLIResult::Command::INIT;
            if (i + 1 < argc) {
                result.project_directory = argv[++i];
            }
        } else if (arg == "-t" || arg == "--type") {
            if (i + 1 < argc) {
                result.builder_type = argv[++i];
            }
        } else if (arg == "-n" || arg == "--name") {
            if (i + 1 < argc) {
                result.config.set_project_name(argv[++i]);
            }
        } else if (arg == "-s" || arg == "--standard") {
            if (i + 1 < argc) {
                std::string std_str = argv[++i];
                if (std_str == "11") result.config.set_cpp_standard(CppStandard::CPP11);
                else if (std_str == "14") result.config.set_cpp_standard(CppStandard::CPP14);
                else if (std_str == "17") result.config.set_cpp_standard(CppStandard::CPP17);
                else if (std_str == "20") result.config.set_cpp_standard(CppStandard::CPP20);
                else if (std_str == "23") result.config.set_cpp_standard(CppStandard::CPP23);
            }
        } else if (arg == "-m" || arg == "--mode") {
            if (i + 1 < argc) {
                std::string mode_str = argv[++i];
                if (mode_str == "debug") result.config.set_build_mode(BuildMode::DEBUG);
                else if (mode_str == "release") result.config.set_build_mode(BuildMode::RELEASE);
                else if (mode_str == "relwithdebinfo") result.config.set_build_mode(BuildMode::RELWITHDEBINFO);
            }
        } else if (arg == "-b" || arg == "--build-dir") {
            if (i + 1 < argc) {
                result.config.set_output_directory(argv[++i]);
            }
        } else if (arg == "-d" || arg == "--dependency") {
            if (i + 1 < argc) {
                result.config.add_dependency(argv[++i]);
            }
        } else if (arg == "-I" || arg == "--include") {
            if (i + 1 < argc) {
                result.config.add_include_dir(argv[++i]);
            }
        } else if (arg == "-c" || arg == "--compile-option") {
            if (i + 1 < argc) {
                result.config.add_compile_option(argv[++i]);
            }
        } else if (arg == "-l" || arg == "--link-option") {
            if (i + 1 < argc) {
                result.config.add_link_option(argv[++i]);
            }
        } else if (arg == "--executable") {
            result.config.set_target_type(TargetType::EXECUTABLE);
        } else if (arg == "--static-lib") {
            result.config.set_target_type(TargetType::STATIC_LIB);
        } else if (arg == "--shared-lib") {
            result.config.set_target_type(TargetType::SHARED_LIB);
        } else if (arg == "-V" || arg == "--verbose") {
            result.verbose = true;
        } else if (arg.find("-") == 0) {
            throw std::invalid_argument("Unknown option: " + arg);
        } else {
            // 未识别的参数作为项目目录
            result.project_directory = arg;
        }
    }
    
    return result;
}

void CLI::show_help() {
    std::cout << "C++ Build Generator - v1.0.0\n";
    std::cout << "A tool to generate Makefile or CMakeLists.txt for C++ projects\n\n";
    std::cout << "Usage: cpp-build-gen [OPTIONS] [DIRECTORY]\n\n";
    std::cout << "Commands:\n";
    std::cout << "  -i, --init [DIR]      Initialize a new C++ project in the specified directory\n";
    std::cout << "  -h, --help            Show this help message\n";
    std::cout << "  -v, --version         Show version information\n\n";
    std::cout << "Options:\n";
    std::cout << "  -t, --type TYPE       Build system type (cmake|makefile) [default: cmake]\n";
    std::cout << "  -n, --name NAME       Project name\n";
    std::cout << "  -s, --standard VER    C++ standard version (11|14|17|20|23) [default: 17]\n";
    std::cout << "  -m, --mode MODE       Build mode (debug|release|relwithdebinfo) [default: debug]\n";
    std::cout << "  -b, --build-dir DIR   Output build directory [default: build]\n";
    std::cout << "  -d, --dependency DEP  Add a dependency library (can be used multiple times)\n";
    std::cout << "  -I, --include DIR     Add an include directory (can be used multiple times)\n";
    std::cout << "  -c, --compile-option OPT  Add a compiler option (can be used multiple times)\n";
    std::cout << "  -l, --link-option OPT     Add a linker option (can be used multiple times)\n";
    std::cout << "  --executable          Build as executable (default)\n";
    std::cout << "  --static-lib          Build as static library\n";
    std::cout << "  --shared-lib          Build as shared library\n";
    std::cout << "  -V, --verbose         Enable verbose output\n\n";
    std::cout << "Examples:\n";
    std::cout << "  cpp-build-gen --init my_project\n";
    std::cout << "  cpp-build-gen -t makefile -n my_app -s 20\n";
    std::cout << "  cpp-build-gen -d pthread -I ./include\n";
    std::cout << "  cpp-build-gen --static-lib -m release\n";
}

void CLI::show_version() {
    std::cout << "C++ Build Generator v1.0.0\n";
    std::cout << "Copyright (C) 2024\n";
    std::cout << "A modern C++ build system generator using C++17 features\n";
}

bool CLI::initialize_project(const fs::path& directory, const std::string& project_name) {
    try {
        if (!create_directory_structure(directory)) {
            return false;
        }
        
        fs::path src_dir = directory / "src";
        fs::path include_dir = directory / "include";
        
        if (!create_default_source_file(src_dir, project_name)) {
            return false;
        }
        
        if (!create_default_header_file(include_dir, project_name)) {
            return false;
        }
        
        if (!create_gitignore_file(directory)) {
            return false;
        }
        
        if (!create_readme_file(directory, project_name)) {
            return false;
        }
        
        std::cout << "Project initialized successfully in: " << directory << "\n";
        std::cout << "Structure:\n";
        std::cout << "  " << directory.filename() << "/\n";
        std::cout << "    ├─ src/\n";
        std::cout << "    │  └─ main.cpp\n";
        std::cout << "    ├─ include/\n";
        std::cout << "    │  └─ " << project_name << ".h\n";
        std::cout << "    ├─ tests/\n";
        std::cout << "    ├─ examples/\n";
        std::cout << "    ├─ build/\n";
        std::cout << "    ├─ .gitignore\n";
        std::cout << "    └─ README.md\n";
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error initializing project: " << e.what() << "\n";
        return false;
    }
}

bool CLI::create_directory_structure(const fs::path& root) {
    std::vector<fs::path> dirs = {
        root,
        root / "src",
        root / "include",
        root / "tests",
        root / "examples",
        root / "build"
    };
    
    for (const auto& dir : dirs) {
        if (!fs::exists(dir)) {
            if (!fs::create_directories(dir)) {
                return false;
            }
        }
    }
    
    return true;
}

bool CLI::create_default_source_file(const fs::path& src_dir, const std::string& project_name) {
    fs::path file_path = src_dir / "main.cpp";
    
    std::string content;
    content += "#include <iostream>\n";
    content += "#include \"" + project_name + ".h\"\n\n";
    content += "int main(int argc, char* argv[]) {\n";
    content += "    std::cout << \"Hello, " + project_name + "!\" << std::endl;\n";
    content += "    return 0;\n";
    content += "}\n";
    
    std::ofstream file(file_path);
    if (!file.is_open()) {
        return false;
    }
    file << content;
    file.close();
    
    return true;
}

bool CLI::create_default_header_file(const fs::path& include_dir, const std::string& project_name) {
    fs::path file_path = include_dir / (project_name + ".h");
    
    std::string guard = project_name;
    std::transform(guard.begin(), guard.end(), guard.begin(), ::toupper);
    guard += "_H";
    
    std::string content;
    content += "#ifndef " + guard + "\n";
    content += "#define " + guard + "\n\n";
    content += "// " + project_name + " - Main Header File\n";
    content += "#include <string>\n\n";
    content += "namespace " + project_name + " {\n\n";
    content += "// Add your classes and functions here\n";
    content += "\n";
    content += "}";
    content += "// namespace " + project_name + "\n\n";
    content += "#endif // " + guard + "\n";
    
    std::ofstream file(file_path);
    if (!file.is_open()) {
        return false;
    }
    file << content;
    file.close();
    
    return true;
}

bool CLI::create_gitignore_file(const fs::path& root) {
    fs::path file_path = root / ".gitignore";
    
    std::string content;
    content += "# Build directories\n";
    content += "build/\n";
    content += "build-*/\n";
    content += "out/\n";
    content += "bin/\n";
    content += "obj/\n\n";
    content += "# CMake\n";
    content += "CMakeLists.txt.user\n";
    content += "CMakeCache.txt\n";
    content += "CMakeFiles/\n";
    content += "CMakeScripts/\n";
    content += "Testing/\n";
    content += "Makefile\n";
    content += "cmake_install.cmake\n";
    content += "install_manifest.txt\n";
    content += "compile_commands.json\n";
    content += "CTestTestfile.cmake\n\n";
    content += "# Object files\n";
    content += "*.o\n";
    content += "*.obj\n";
    content += "*.ko\n";
    content += "*.elf\n\n";
    content += "# Libraries\n";
    content += "*.lib\n";
    content += "*.a\n";
    content += "*.la\n";
    content += "*.lo\n";
    content += "*.def\n";
    content += "*.exp\n\n";
    content += "# Shared libraries\n";
    content += "*.dll\n";
    content += "*.so\n";
    content += "*.so.*\n";
    content += "*.dylib\n\n";
    content += "# Executables\n";
    content += "*.exe\n";
    content += "*.out\n";
    content += "*.app\n";
    content += "*.i*86\n";
    content += "*.x86_64\n";
    content += "*.hex\n\n";
    content += "# Debug files\n";
    content += "*.dSYM/\n";
    content += "*.su\n";
    content += "*.idb\n";
    content += "*.pdb\n\n";
    content += "# IDE\n";
    content += ".vscode/\n";
    content += ".idea/\n";
    content += "*.swp\n";
    content += "*.swo\n";
    content += "*~\n\n";
    content += "# OS specific\n";
    content += "Thumbs.db\n";
    content += "*.DS_Store\n";
    
    std::ofstream file(file_path);
    if (!file.is_open()) {
        return false;
    }
    file << content;
    file.close();
    
    return true;
}

bool CLI::create_readme_file(const fs::path& root, const std::string& project_name) {
    fs::path file_path = root / "README.md";
    
    std::string content;
    content += "# " + project_name + "\n\n";
    content += "A modern C++ project generated by C++ Build Generator\n\n";
    content += "## Features\n\n";
    content += "- C++" + std::to_string(17) + " standard\n";
    content += "- CMake/Makefile build system\n";
    content += "- Modern project structure\n";
    content += "- Ready for development\n\n";
    content += "## Build Instructions\n\n";
    content += "### Using CMake\n\n";
    content += "```bash\n";
    content += "mkdir build\n";
    content += "cd build\n";
    content += "cmake ..\n";
    content += "make\n";
    content += "```\n\n";
    content += "### Using Makefile\n\n";
    content += "```bash\n";
    content += "make\n";
    content += "```\n\n";
    content += "## Project Structure\n\n";
    content += "```\n";
    content += project_name + "/\n";
    content += "├─ src/              # Source files\n";
    content += "├─ include/          # Header files\n";
    content += "├─ tests/            # Test files\n";
    content += "├─ examples/         # Example files\n";
    content += "├─ build/            # Build output\n";
    content += "└─ README.md\n";
    content += "```\n\n";
    content += "## License\n\n";
    content += "MIT\n";
    
    std::ofstream file(file_path);
    if (!file.is_open()) {
        return false;
    }
    file << content;
    file.close();
    
    return true;
}
