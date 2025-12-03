# cpp-build-gen

一个现代化的C++构建文件生成器，支持自动扫描项目源码并生成Makefile或CMakeLists.txt文件。

## 功能特性

### 1. 智能源码扫描
- 使用C++17文件系统库递归遍历目录
- 自动识别.cpp, .cc, .cxx, .c源文件
- 自动识别.h, .hpp, .hh, .hxx头文件
- 内置过滤机制排除构建目录(build)和隐藏文件夹(.git, .svn等)
- 自动收集包含目录

### 2. 双模式生成引擎
- **CMake模式**: 遵循现代CMake最佳实践，使用基于目标的指令集
- **Makefile模式**: 包含自动依赖追踪规则，支持增量编译

### 3. 项目配置管理
- 支持指定项目名称
- 支持选择C++标准版本(17, 20, 23)
- 支持切换构建目标类型(可执行文件或静态库)
- 支持调试模式与发布模式预设编译选项

### 4. 依赖库注入
- 支持用户输入外部库名称
- 支持用户输入链接参数
- CMake模式自动生成find_package指令
- Makefile模式直接追加链接器标志

### 5. 项目脚手架初始化
- 快速搭建标准化C++工程结构
- 自动创建src、include、tests、build目录
- 生成默认的入口文件(main.cpp)
- 生成通用的.gitignore文件

### 6. 面向对象设计
- 采用策略模式组织代码结构
- 抽象生成器基类+具体实现类
- 解耦文件扫描、配置管理与文本生成逻辑

## 安装

### 使用CMake构建
```bash
mkdir -p build
cd build
cmake ..
make
make install
```

### 使用Makefile构建
```bash
make
make install
```

## 使用方法

### 初始化新项目
```bash
cpp-build-gen init MyProject
```

这将创建以下目录结构：
```
MyProject/
├─ build/          # 构建输出目录
├─ include/        # 头文件目录
├─ src/            # 源文件目录
└─ tests/          # 测试文件目录
```

### 生成构建文件

在项目根目录下运行：
```bash
cpp-build-gen
```

这将自动扫描源码并生成CMakeLists.txt文件。

### 生成Makefile
```bash
cpp-build-gen -g makefile
```

### 自定义配置选项
```bash
# 指定项目名称和C++标准
cpp-build-gen -p MyProject -s 20

# 调试模式构建
cpp-build-gen -b Debug

# 生成静态库
cpp-build-gen -t static_library

# 添加包含目录和库
cpp-build-gen -I /usr/local/include -l pthread -l boost
```

### 查看帮助
```bash
cpp-build-gen --help
```

## 命令行选项

| 选项 | 描述 |
|------|------|
| `init|initialize [PROJECT_NAME]` | 初始化新的C++项目 |
| `-h, --help` | 显示帮助信息 |
| `-v, --version` | 显示版本信息 |
| `-g, --generator TYPE` | 构建系统生成器(cmake或makefile) |
| `-p, --project-name NAME` | 项目名称 |
| `-s, --std VERSION` | C++标准版本(17, 20, 23) |
| `-b, --build-type TYPE` | 构建类型(Debug或Release) |
| `-t, --target-type TYPE` | 目标类型(executable或static_library) |
| `-I, --include DIR` | 添加包含目录 |
| `-l, --library LIB` | 添加链接库 |
| `-L, --link-flag FLAG` | 添加链接器标志 |

## 示例

### 1. 创建新项目并生成构建文件
```bash
# 创建项目
cpp-build-gen init HelloWorld
cd HelloWorld

# 生成CMakeLists.txt
cpp-build-gen

# 构建项目
mkdir -p build
cd build
cmake ..
make
./HelloWorld
```

### 2. 生成Makefile并使用调试模式
```bash
cpp-build-gen -g makefile -b Debug
make
./MyProject
```

### 3. 生成静态库
```bash
cpp-build-gen -t static_library
make
```

## 技术栈

- C++17
- 标准库(文件系统库, 智能指针等)
- 面向对象设计模式(策略模式)

## 构建输出示例

### CMakeLists.txt示例
```cmake
cmake_minimum_required(VERSION 3.10)

project(MyProject
    LANGUAGES CXX
    VERSION 1.0.0
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

target_compile_options(MyProject PRIVATE
    -O2
    -DNDEBUG
)

target_include_directories(MyProject PRIVATE
    src
    include
)

add_executable(MyProject 
    src/main.cpp
)

target_link_libraries(MyProject PRIVATE
    pthread
)
```

### Makefile示例
```makefile
CXX = g++
CXXFLAGS = -std=c++17 -O2 -DNDEBUG -Isrc -Iinclude
LDFLAGS = -lpthread

OBJ = src/main.o
TARGET = MyProject

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) $(LDFLAGS) -o $@

src/main.o: src/main.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)
```

## 许可证

MIT License
