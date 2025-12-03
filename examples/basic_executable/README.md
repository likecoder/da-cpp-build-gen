# 基础可执行项目示例

这是一个简单的C++可执行项目示例，用于演示cpp-build-gen工具的基本用法。

## 项目结构

```
basic_executable/
├── include/
│   └── hello.h          # 头文件
└── src/
    ├── main.cpp         # 主程序文件
    └── hello.cpp        # 实现文件
```

## 使用方法

### 1. 生成构建文件

使用cpp-build-gen工具生成Makefile：
```bash
cpp-build-gen generate --builder makefile --name hello_world --std c++17
```

或者生成CMakeLists.txt：
```bash
cpp-build-gen generate --builder cmake --name hello_world --std c++17
```

### 2. 构建项目

如果使用Makefile：
```bash
make
```

如果使用CMake：
```bash
mkdir build && cd build
cmake ..
make
```

### 3. 运行程序

```bash
./hello_world
```

预期输出：
```
Hello, World!
Hello from C++ Build Generator!
```

## 可用命令行选项

- `--builder`: 指定构建器类型 (makefile 或 cmake)
- `--name`: 指定项目名称 (默认: my_project)
- `--std`: 指定C++标准 (c++17, c++20等)
- `--mode`: 指定构建模式 (debug 或 release)
- `--target`: 指定目标类型 (executable 或 library)
- `--directory`: 指定项目目录
- `--verbose`: 显示详细输出

## 示例命令

生成Debug模式的Makefile：
```bash
cpp-build-gen generate --builder makefile --name hello_world --mode debug
```

生成Release模式的CMakeLists.txt：
```bash
cpp-build-gen generate --builder cmake --name hello_world --mode release
```
