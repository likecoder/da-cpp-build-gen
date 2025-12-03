#include "hello.h"
#include <iostream>

Hello::Hello(const std::string& name) : name(name) {
}

void Hello::greet() const {
    std::cout << "Hello from " << name << "!" << std::endl;
}
