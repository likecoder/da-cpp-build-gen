# C++ Build Generator - 项目构建Makefile

# 项目名称
PROJECT_NAME = cpp-build-gen

# 编译器
CXX = g++

# C++标准
CXX_STANDARD = c++17

# 编译选项
CXXFLAGS = -std=$(CXX_STANDARD) -Wall -Wextra -pedantic -Werror -I src/include

# 链接选项
LDFLAGS = -lstdc++fs

# 源文件
SOURCE_FILES = \
    src/source/main.cpp \
    src/source/file_scanner.cpp \
    src/source/project_config.cpp \
    src/source/builder.cpp \
    src/source/cli.cpp

# 目标文件
OBJECT_FILES = $(SOURCE_FILES:.cpp=.o)

# 输出目录
BUILD_DIR = build
BIN_DIR = $(BUILD_DIR)/bin

# 默认目标
all: $(BIN_DIR)/$(PROJECT_NAME)

# 生成可执行文件
$(BIN_DIR)/$(PROJECT_NAME): $(OBJECT_FILES)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(OBJECT_FILES) -o $@ $(LDFLAGS)

# 编译源文件
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 清理目标文件和可执行文件
clean:
	rm -f $(OBJECT_FILES)
	rm -rf $(BUILD_DIR)

# 安装到系统
install: $(BIN_DIR)/$(PROJECT_NAME)
	install -d /usr/local/bin
	install $(BIN_DIR)/$(PROJECT_NAME) /usr/local/bin

# 卸载
uninstall:
	rm -f /usr/local/bin/$(PROJECT_NAME)

# 测试
test: $(BIN_DIR)/$(PROJECT_NAME)
	@cd tests && make test

# 帮助信息
help:
	@echo "Available targets:"
	@echo "  all       - Build the project"
	@echo "  clean     - Clean build files"
	@echo "  install   - Install to system"
	@echo "  uninstall - Uninstall from system"
	@echo "  test      - Run tests"
	@echo "  help      - Show this help"

.PHONY: all clean install uninstall test help
