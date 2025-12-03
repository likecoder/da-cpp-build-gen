# Makefile for cpp-build-gen
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Werror -Iinclude
LDFLAGS = 

SOURCES = src/main.cpp \
          src/Builder.cpp \
          src/MakefileBuilder.cpp \
          src/CMakeBuilder.cpp \
          src/SourceScanner.cpp \
          src/ProjectInitializer.cpp \
          src/CommandLineParser.cpp

OBJECTS = $(SOURCES:.cpp=.o)
TARGET = cpp-build-gen

.PHONY: all clean install

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) $(LDFLAGS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

install:
	install -m 755 $(TARGET) /usr/local/bin
