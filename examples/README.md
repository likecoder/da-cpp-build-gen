# C++ Build Generator - 示例

这个目录包含了使用cpp-build-gen工具的各种示例。

## 示例列表

### 1. 基础可执行项目 (basic_executable)
一个简单的C++可执行项目示例，包含：
- 单个源文件
- 基本的项目结构
- Makefile和CMakeLists.txt生成示例

### 2. 库项目 (library_project)
一个C++库项目示例，包含：
- 多个源文件和头文件
- 静态库构建配置
- 依赖管理示例

### 3. 复杂项目 (complex_project)
一个更复杂的C++项目示例，包含：
- 多目录源文件结构
- 外部依赖库
- 高级构建配置

## 如何使用示例

1. 首先构建cpp-build-gen工具：
```bash
cd ..
mkdir build && cd build
cmake ..
make
```

2. 然后进入示例目录并运行工具：
```bash
cd examples/basic_executable
../../build/bin/cpp-build-gen generate --builder makefile
```

3. 使用生成的构建文件构建项目：
```bash
make
```

## 创建自己的示例

你可以在这个目录下创建自己的示例项目，测试cpp-build-gen工具的各种功能。
