#pragma once

#include "Builder.h"

class MakefileBuilder : public Builder {
public:
    void generate(const ProjectConfig& config) override;
private:
    std::string generate_object_files(const ProjectConfig& config) const;
    std::string generate_dependency_rules(const ProjectConfig& config) const;
    std::string generate_target_rules(const ProjectConfig& config) const;
    std::string generate_clean_rule() const;
};
