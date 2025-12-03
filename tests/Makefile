# C++ Build Generator - 测试Makefile

# 编译器
CXX = g++

# C++标准
CXX_STANDARD = c++17

# 编译选项
CXXFLAGS = -std=$(CXX_STANDARD) -Wall -Wextra -pedantic -I ../src/include

# 链接选项
LDFLAGS = -lstdc++fs

# 主项目源文件
MAIN_SOURCES = \
    ../src/source/file_scanner.cpp \
    ../src/source/project_config.cpp \
    ../src/source/builder.cpp \
    ../src/source/cli.cpp

# 测试源文件
TEST_SOURCES = \
    test_file_scanner.cpp \
    test_project_config.cpp \
    test_builder.cpp \
    test_cli.cpp

# 输出目录
BUILD_DIR = build

# 默认目标
all: $(TEST_SOURCES:.cpp=.test)

# 运行所有测试
test: all
	@for test in $(TEST_SOURCES:.cpp=.test); do \
        echo "Running $$test..."; \
        ./$$test; \
    done

# 编译测试
%.test: %.cpp $(MAIN_SOURCES)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

# 清理
clean:
	rm -f $(TEST_SOURCES:.cpp=.test)
	rm -rf $(BUILD_DIR)

# 帮助
help:
	@echo "Available targets:"
	@echo "  all       - Build all tests"
	@echo "  test      - Run all tests"
	@echo "  clean     - Clean test files"
	@echo "  help      - Show this help"

.PHONY: all test clean help
