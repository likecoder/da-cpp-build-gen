#include "Builder.h"

std::string Builder::get_compiler_flags(const ProjectConfig& config) const {
    std::string flags = "-std=c++" + config.cpp_standard;
    
    if (config.build_type == "Debug") {
        flags += " -g -O0 -Wall -Wextra -pedantic";
    } else {
        flags += " -O2 -DNDEBUG";
    }
    
    for (const auto& include_dir : config.include_dirs) {
        flags += " -I" + include_dir;
    }
    
    return flags;
}

std::string Builder::get_linker_flags(const ProjectConfig& config) const {
    std::string flags;
    
    for (const auto& lib : config.libraries) {
        flags += " -l" + lib;
    }
    
    for (const auto& flag : config.link_flags) {
        flags += " " + flag;
    }
    
    return flags;
}
