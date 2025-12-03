#pragma once

#include "Builder.h"

class CMakeBuilder : public Builder {
public:
    void generate(const ProjectConfig& config) override;
private:
    std::string generate_cmake_version() const;
    std::string generate_project_info(const ProjectConfig& config) const;
    std::string generate_target(const ProjectConfig& config) const;
    std::string generate_include_directories(const ProjectConfig& config) const;
    std::string generate_libraries(const ProjectConfig& config) const;
    std::string generate_compile_options(const ProjectConfig& config) const;
};
