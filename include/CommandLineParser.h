#pragma once

#include <string>
#include <vector>
#include <unordered_map>

struct CommandLineOptions {
    std::string command = "generate";
    std::string generator_type = "cmake";
    std::string project_name = "MyProject";
    std::string cpp_standard = "17";
    std::string build_type = "Release";
    std::string target_type = "executable";
    std::vector<std::string> include_dirs;
    std::vector<std::string> libraries;
    std::vector<std::string> link_flags;
    bool help = false;
    bool version = false;
};

class CommandLineParser {
public:
    CommandLineParser(int argc, char* argv[]);
    
    CommandLineOptions parse();
    
    void print_help() const;
    void print_version() const;
    
private:
    void validate_options(CommandLineOptions& options) const;
    
    int argc_;
    char** argv_;
    std::string program_name_;
};
