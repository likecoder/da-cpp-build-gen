#ifndef HELLO_H
#define HELLO_H

#include <string>

class Hello {
private:
    std::string name;
    
public:
    Hello(const std::string& name);
    void greet() const;
};

#endif // HELLO_H
