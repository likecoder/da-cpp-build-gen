#include <iostream>
#include "hello.h"

int main() {
    std::cout << "Hello, World!" << std::endl;
    
    Hello hello("C++ Build Generator");
    hello.greet();
    
    return 0;
}
