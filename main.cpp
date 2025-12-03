#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <memory>
#include <algorithm>
#include <map>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

// 项目配置类
class ProjectConfig {
public:
    enum class BuildType {
        EXECUTABLE,
        STATIC_LIBRARY,
        SHARED_LIBRARY
    };

    enum class Mode {
        DEBUG,
        RELEASE
    };

    ProjectConfig() : 
        projectName("MyCppProject"),
        cppStandard("17"),
        buildType(BuildType::EXECUTABLE),
        mode(Mode::DEBUG),
        srcDir("src"),
        includeDir("include"),
        buildDir("build")
    {}

    // 获取器和设置器
    std::string getProjectName() const { return projectName; }
    void setProjectName(const std::string& name) { projectName = name; }

    std::string getCppStandard() const { return cppStandard; }
    void setCppStandard(const std::string& standard) { cppStandard = standard; }

    BuildType getBuildType() const { return buildType; }
    void setBuildType(BuildType type) { buildType = type; }

    Mode getMode() const { return mode; }
    void setMode(Mode m) { mode = m; }

    std::string getSrcDir() const { return srcDir; }
    void setSrcDir(const std::string& dir) { srcDir = dir; }

    std::string getIncludeDir() const { return includeDir; }
    void setIncludeDir(const std::string& dir) { includeDir = dir; }

    std::string getBuildDir() const { return buildDir; }
    void setBuildDir(const std::string& dir) { buildDir = dir; }

    std::vector<std::string>& getLibraries() { return libraries; }
    const std::vector<std::string>& getLibraries() const { return libraries; }

private:
    std::string projectName;
    std::string cppStandard;
    BuildType buildType;
    Mode mode;
    std::string srcDir;
    std::string includeDir;
    std::string buildDir;
    std::vector<std::string> libraries;
};

// 源码扫描结果
struct ScanResult {
    std::vector<fs::path> sourceFiles;
    std::vector<fs::path> headerFiles;
    std::vector<fs::path> includeDirectories;
};

// 智能源码扫描模块
class SourceScanner {
public:
    ScanResult scan(const ProjectConfig& config) {
        ScanResult result;
        
        // 扫描源文件目录
        if (fs::exists(config.getSrcDir()) && fs::is_directory(config.getSrcDir())) {
            scanDirectory(config.getSrcDir(), result.sourceFiles, result.headerFiles);
        }
        
        // 扫描头文件目录
        if (fs::exists(config.getIncludeDir()) && fs::is_directory(config.getIncludeDir())) {
            scanDirectory(config.getIncludeDir(), result.sourceFiles, result.headerFiles);
            result.includeDirectories.push_back(config.getIncludeDir());
        }
        
        // 添加项目根目录作为包含目录
        result.includeDirectories.push_back(".");
        
        return result;
    }

private:
    void scanDirectory(const fs::path& dirPath, 
                       std::vector<fs::path>& sourceFiles, 
                       std::vector<fs::path>& headerFiles) {
        
        for (const auto& entry : fs::recursive_directory_iterator(dirPath)) {
            
            if (fs::is_directory(entry)) {
                // 过滤构建目录和隐藏文件夹
                if (entry.path().filename().string() == "build" ||
                    entry.path().filename().string().front() == '.') {
                    // 跳过该目录
                }
                continue;
            }
            
            if (fs::is_regular_file(entry)) {
                std::string extension = entry.path().extension().string();
                
                // 识别源文件
                if (extension == ".cpp" || extension == ".cxx" || extension == ".cc" || extension == ".c") {
                    sourceFiles.push_back(entry.path());
                }
                // 识别头文件
                else if (extension == ".h" || extension == ".hpp" || extension == ".hh" || extension == ".hxx") {
                    headerFiles.push_back(entry.path());
                }
            }
        }
    }
};

// 抽象生成器基类（策略模式）
class BuildFileGenerator {
public:
    virtual ~BuildFileGenerator() = default;
    
    virtual void generate(const ProjectConfig& config, const ScanResult& scanResult) = 0;
    
protected:
    // 辅助函数：将路径转换为字符串
    std::string pathToString(const fs::path& path) {
        return path.string();
    }
    
    // 辅助函数：获取文件名（不含扩展名）
    std::string getFileNameWithoutExtension(const fs::path& path) {
        return path.stem().string();
    }
};

// Makefile生成器
class MakefileGenerator : public BuildFileGenerator {
public:
    void generate(const ProjectConfig& config, const ScanResult& scanResult) override {
        std::ofstream makefile("Makefile");
        
        if (!makefile) {
            std::cerr << "Error: Could not create Makefile" << std::endl;
            return;
        }
        
        // 项目名称
        std::string targetName = config.getProjectName();
        
        // 源文件列表
        std::vector<std::string> sourceFileStrings;
        for (const auto& src : scanResult.sourceFiles) {
            sourceFileStrings.push_back(pathToString(src));
        }
        
        // 目标文件列表
        std::vector<std::string> objectFileStrings;
        for (const auto& src : scanResult.sourceFiles) {
            objectFileStrings.push_back(getFileNameWithoutExtension(src) + ".o");
        }
        
        // 编译选项
        std::string compileFlags = "-std=c++" + config.getCppStandard() + " -Wall -Wextra";
        if (config.getMode() == ProjectConfig::Mode::DEBUG) {
            compileFlags += " -g -O0";
        } else {
            compileFlags += " -O2";
        }
        
        // 包含目录
        std::string includeFlags;
        for (const auto& incDir : scanResult.includeDirectories) {
            includeFlags += " -I" + pathToString(incDir);
        }
        
        // 链接库
        std::string linkFlags;
        for (const auto& lib : config.getLibraries()) {
            linkFlags += " -l" + lib;
        }
        
        // 生成Makefile内容
        makefile << "# Makefile for " << targetName << std::endl;
        makefile << std::endl;
        
        // 变量定义
        makefile << "CXX = g++" << std::endl;
        makefile << "CXXFLAGS = " << compileFlags << includeFlags << std::endl;
        makefile << "LDFLAGS = " << linkFlags << std::endl;
        makefile << std::endl;
        
        makefile << "TARGET = " << targetName << std::endl;
        makefile << "SRCS = " << joinStrings(sourceFileStrings, " ") << std::endl;
        makefile << "OBJS = " << joinStrings(objectFileStrings, " ") << std::endl;
        makefile << std::endl;
        
        // 目标规则
        makefile << ".PHONY: all clean" << std::endl;
        makefile << std::endl;
        
        makefile << "all: $(TARGET)" << std::endl;
        makefile << std::endl;
        
        // 链接规则
        makefile << "$(TARGET): $(OBJS)" << std::endl;
        makefile << "\t$(CXX) $(OBJS) -o $@ $(LDFLAGS)" << std::endl;
        makefile << std::endl;
        
        // 编译规则（带依赖追踪）
        makefile << "%.o: %.cpp" << std::endl;
        makefile << "\t$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@" << std::endl;
        makefile << std::endl;
        
        // 清理规则
        makefile << "clean:" << std::endl;
        makefile << "\trm -f $(TARGET) $(OBJS) $(OBJS:.o=.d)" << std::endl;
        makefile << std::endl;
        
        // 包含依赖文件
        makefile << "-include $(OBJS:.o=.d)" << std::endl;
        
        makefile.close();
        std::cout << "Makefile generated successfully!" << std::endl;
    }

private:
    // 辅助函数：连接字符串向量
    std::string joinStrings(const std::vector<std::string>& strings, const std::string& delimiter) {
        std::string result;
        for (size_t i = 0; i < strings.size(); ++i) {
            if (i > 0) {
                result += delimiter;
            }
            result += strings[i];
        }
        return result;
    }
};

// CMakeLists生成器
class CMakeListsGenerator : public BuildFileGenerator {
public:
    void generate(const ProjectConfig& config, const ScanResult& scanResult) override {
        std::ofstream cmakeFile("CMakeLists.txt");
        
        if (!cmakeFile) {
            std::cerr << "Error: Could not create CMakeLists.txt" << std::endl;
            return;
        }
        
        // 项目名称和C++标准
        cmakeFile << "cmake_minimum_required(VERSION 3.10)" << std::endl;
        cmakeFile << "project(" << config.getProjectName() << " LANGUAGES CXX)" << std::endl;
        cmakeFile << std::endl;
        
        cmakeFile << "set(CMAKE_CXX_STANDARD " << config.getCppStandard() << ")" << std::endl;
        cmakeFile << "set(CMAKE_CXX_STANDARD_REQUIRED ON)" << std::endl;
        cmakeFile << std::endl;
        
        // 编译选项
        std::string compileOptions = "-Wall -Wextra";
        if (config.getMode() == ProjectConfig::Mode::DEBUG) {
            compileOptions += " -g -O0";
        } else {
            compileOptions += " -O2";
        }
        
        cmakeFile << "add_compile_options(" << compileOptions << ")" << std::endl;
        cmakeFile << std::endl;
        
        // 源文件列表
        std::vector<std::string> sourceFileStrings;
        for (const auto& src : scanResult.sourceFiles) {
            sourceFileStrings.push_back(pathToString(src));
        }
        
        // 创建目标
        if (config.getBuildType() == ProjectConfig::BuildType::EXECUTABLE) {
            cmakeFile << "add_executable(" << config.getProjectName() << " ";
        } else if (config.getBuildType() == ProjectConfig::BuildType::STATIC_LIBRARY) {
            cmakeFile << "add_library(" << config.getProjectName() << " STATIC ";
        } else if (config.getBuildType() == ProjectConfig::BuildType::SHARED_LIBRARY) {
            cmakeFile << "add_library(" << config.getProjectName() << " SHARED ";
        }
        
        for (size_t i = 0; i < sourceFileStrings.size(); ++i) {
            if (i > 0) {
                cmakeFile << " ";
            }
            cmakeFile << sourceFileStrings[i];
        }
        
        cmakeFile << ")" << std::endl;
        cmakeFile << std::endl;
        
        // 包含目录
        for (const auto& incDir : scanResult.includeDirectories) {
            cmakeFile << "target_include_directories(" << config.getProjectName() << " PUBLIC " << pathToString(incDir) << ")" << std::endl;
        }
        cmakeFile << std::endl;
        
        // 链接库
        for (const auto& lib : config.getLibraries()) {
            // 尝试生成查找包的指令
            std::string findPackageCommand = generateFindPackageCommand(lib);
            if (!findPackageCommand.empty()) {
                cmakeFile << findPackageCommand << std::endl;
            }
            
            cmakeFile << "target_link_libraries(" << config.getProjectName() << " PUBLIC " << lib << ")" << std::endl;
        }
        
        cmakeFile.close();
        std::cout << "CMakeLists.txt generated successfully!" << std::endl;
    }

private:
    // 辅助函数：生成查找包的指令
    std::string generateFindPackageCommand(const std::string& libName) {
        // 常见库的查找包指令映射
        std::map<std::string, std::string> packageMap = {
            {"boost", "find_package(Boost REQUIRED)"},
            {"opencv", "find_package(OpenCV REQUIRED)"},
            {"eigen3", "find_package(Eigen3 REQUIRED)"},
            {"qt5", "find_package(Qt5 COMPONENTS Core Widgets REQUIRED)"},
            {"sdl2", "find_package(SDL2 REQUIRED)"},
        };
        
        auto it = packageMap.find(libName);
        if (it != packageMap.end()) {
            return it->second;
        }
        
        // 对于不认识的库，不生成查找包指令
        return "";
    }
};

// 项目脚手架初始化模块
class ProjectInitializer {
public:
    void initialize(const std::string& projectName) {
        // 创建项目目录结构
        createDirectory(projectName);
        fs::current_path(projectName);
        
        createDirectory("src");
        createDirectory("include");
        createDirectory("tests");
        
        // 创建默认的入口文件
        createSourceFile();
        
        // 创建版本控制忽略文件
        createGitignore();
        
        std::cout << "Project " << projectName << " initialized successfully!" << std::endl;
        std::cout << "Structure:" << std::endl;
        std::cout << "  " << projectName << "/" << std::endl;
        std::cout << "    src/" << std::endl;
        std::cout << "      main.cpp" << std::endl;
        std::cout << "    include/" << std::endl;
        std::cout << "    tests/" << std::endl;
        std::cout << "    .gitignore" << std::endl;
    }

private:
    void createDirectory(const std::string& dirName) {
        if (!fs::create_directory(dirName)) {
            std::cerr << "Warning: Directory " << dirName << " already exists" << std::endl;
        }
    }
    
    void createSourceFile() {
        std::ofstream mainFile("src/main.cpp");
        if (!mainFile) {
            std::cerr << "Error: Could not create src/main.cpp" << std::endl;
            return;
        }
        
        mainFile << "#include <iostream>\n";
        mainFile << "\n";
        mainFile << "int main() {\n";
        mainFile << "    std::cout << \"Hello, World!\" << std::endl;\n";
        mainFile << "    return 0;\n";
        mainFile << "}\n";
        
        mainFile.close();
    }
    
    void createGitignore() {
        std::ofstream gitignoreFile(".gitignore");
        if (!gitignoreFile) {
            std::cerr << "Error: Could not create .gitignore" << std::endl;
            return;
        }
        
        // C++项目通用的.gitignore内容
        gitignoreFile << "# Build outputs" << std::endl;
        gitignoreFile << "build/" << std::endl;
        gitignoreFile << "bin/" << std::endl;
        gitignoreFile << "*.o" << std::endl;
        gitignoreFile << "*.so" << std::endl;
        gitignoreFile << "*.dll" << std::endl;
        gitignoreFile << "*.exe" << std::endl;
        gitignoreFile << std::endl;
        
        gitignoreFile << "# Dependencies" << std::endl;
        gitignoreFile << "*.d" << std::endl;
        gitignoreFile << std::endl;
        
        gitignoreFile << "# IDE" << std::endl;
        gitignoreFile << ".vscode/" << std::endl;
        gitignoreFile << ".idea/" << std::endl;
        gitignoreFile << "*.swp" << std::endl;
        gitignoreFile << "*.swo" << std::endl;
        gitignoreFile << "*~" << std::endl;
        gitignoreFile << std::endl;
        
        gitignoreFile << "# OS" << std::endl;
        gitignoreFile << ".DS_Store" << std::endl;
        gitignoreFile << "Thumbs.db" << std::endl;
        gitignoreFile << std::endl;
        
        gitignoreFile << "# Logs" << std::endl;
        gitignoreFile << "*.log" << std::endl;
        gitignoreFile << std::endl;
        
        gitignoreFile << "# Temporary files" << std::endl;
        gitignoreFile << "*.tmp" << std::endl;
        gitignoreFile << "*.temp" << std::endl;
        
        gitignoreFile.close();
    }
};

// 命令行参数解析器
class CommandLineParser {
public:
    CommandLineParser(int argc, char* argv[]) {
        for (int i = 1; i < argc; ++i) {
            args.push_back(std::string(argv[i]));
        }
    }
    
    bool hasOption(const std::string& option) const {
        return std::find(args.begin(), args.end(), option) != args.end();
    }
    
    std::string getOptionValue(const std::string& option) const {
        auto it = std::find(args.begin(), args.end(), option);
        if (it != args.end() && ++it != args.end()) {
            return *it;
        }
        return "";
    }
    
    std::vector<std::string> getRemainingArgs() const {
        return args;
    }
    
    bool isEmpty() const {
        return args.empty();
    }

private:
    std::vector<std::string> args;
};

// 向前声明
void printHelp();
std::vector<std::string> splitString(const std::string& str, char delimiter);

// 主函数
int main(int argc, char* argv[]) {
    CommandLineParser parser(argc, argv);
    
    // 打印帮助信息
    if (parser.hasOption("--help") || parser.hasOption("-h")) {
        printHelp();
        return 0;
    }
    
    // 初始化项目脚手架
    if (parser.hasOption("--init") || parser.hasOption("-i")) {
        std::string projectName = parser.getOptionValue("--init");
        if (projectName.empty()) {
            projectName = parser.getOptionValue("-i");
        }
        if (projectName.empty()) {
            std::cout << "Please specify a project name" << std::endl;
            printHelp();
            return 1;
        }
        
        ProjectInitializer initializer;
        initializer.initialize(projectName);
        return 0;
    }
    
    // 生成构建文件
    if (parser.hasOption("--generate") || parser.hasOption("-g")) {
        std::string generatorType = parser.getOptionValue("--generate");
        if (generatorType.empty()) {
            generatorType = parser.getOptionValue("-g");
        }
        if (generatorType.empty()) {
            std::cout << "Please specify a generator type (makefile or cmake)" << std::endl;
            printHelp();
            return 1;
        }
        
        // 配置项目
        ProjectConfig config;
        
        // 设置项目名称
        if (parser.hasOption("--name")) {
            config.setProjectName(parser.getOptionValue("--name"));
        }
        
        // 设置C++标准
        if (parser.hasOption("--std")) {
            config.setCppStandard(parser.getOptionValue("--std"));
        }
        
        // 设置构建类型
        if (parser.hasOption("--type")) {
            std::string type = parser.getOptionValue("--type");
            if (type == "executable") {
                config.setBuildType(ProjectConfig::BuildType::EXECUTABLE);
            } else if (type == "static") {
                config.setBuildType(ProjectConfig::BuildType::STATIC_LIBRARY);
            } else if (type == "shared") {
                config.setBuildType(ProjectConfig::BuildType::SHARED_LIBRARY);
            } else {
                std::cout << "Unknown build type: " << type << std::endl;
                printHelp();
                return 1;
            }
        }
        
        // 设置构建模式
        if (parser.hasOption("--mode")) {
            std::string mode = parser.getOptionValue("--mode");
            if (mode == "debug") {
                config.setMode(ProjectConfig::Mode::DEBUG);
            } else if (mode == "release") {
                config.setMode(ProjectConfig::Mode::RELEASE);
            } else {
                std::cout << "Unknown mode: " << mode << std::endl;
                printHelp();
                return 1;
            }
        }
        
        // 添加依赖库
        if (parser.hasOption("--libs")) {
            std::string libsString = parser.getOptionValue("--libs");
            std::vector<std::string> libs = splitString(libsString, ',');
            for (const auto& lib : libs) {
                config.getLibraries().push_back(lib);
            }
        }
        
        // 扫描源码
        SourceScanner scanner;
        ScanResult scanResult = scanner.scan(config);
        
        // 选择并创建生成器
        std::unique_ptr<BuildFileGenerator> generator;
        
        if (generatorType == "makefile" || generatorType == "make") {
            generator = std::make_unique<MakefileGenerator>();
        } else if (generatorType == "cmake") {
            generator = std::make_unique<CMakeListsGenerator>();
        } else {
            std::cout << "Unknown generator type: " << generatorType << std::endl;
            printHelp();
            return 1;
        }
        
        // 生成构建文件
        generator->generate(config, scanResult);
        
        return 0;
    }
    
    // 如果没有提供任何有效命令，打印帮助信息
    printHelp();
    return 0;
}

// 打印帮助信息
void printHelp() {
    std::cout << "CppBuildGen - C++ Build File Generator" << std::endl;
    std::cout << "Version 1.0" << std::endl;
    std::cout << std::endl;
    std::cout << "Usage:" << std::endl;
    std::cout << "  cppbuildgen [options]" << std::endl;
    std::cout << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  -h, --help                Show this help message and exit" << std::endl;
    std::cout << "  -i, --init <name>         Initialize a new C++ project with the given name" << std::endl;
    std::cout << "  -g, --generate <type>     Generate build files of the specified type" << std::endl;
    std::cout << "                              Valid types: makefile, cmake" << std::endl;
    std::cout << "  --name <name>             Set the project name" << std::endl;
    std::cout << "  --std <standard>          Set the C++ standard (default: 17)" << std::endl;
    std::cout << "  --type <type>             Set the build target type" << std::endl;
    std::cout << "                              Valid types: executable, static, shared" << std::endl;
    std::cout << "  --mode <mode>             Set the build mode" << std::endl;
    std::cout << "                              Valid modes: debug, release" << std::endl;
    std::cout << "  --libs <libs>             Comma-separated list of libraries to link" << std::endl;
    std::cout << std::endl;
    std::cout << "Examples:" << std::endl;
    std::cout << "  cppbuildgen --init MyProject        Initialize a new project called MyProject" << std::endl;
    std::cout << "  cppbuildgen --generate makefile      Generate a Makefile for the current project" << std::endl;
    std::cout << "  cppbuildgen --generate cmake --std 20 --type static --libs boost,eigen3" << std::endl;
    std::cout << "                                          Generate CMakeLists.txt with C++20, static library, and linked libraries" << std::endl;
}

// 辅助函数：分割字符串
std::vector<std::string> splitString(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(str);
    
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    
    return tokens;
}
