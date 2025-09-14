#ifndef __CONVERTER_HPP__
#define __CONVERTER_HPP__

#include "queue.hpp"
#include "stack.hpp"

class Converter {
private:
    int precedence;
    void copyAll(const Converter&);
public:
    Converter();
    Converter(const Converter&);
    int getPrecedence(const char&) const;
    Queue<char> convertToPostfix( Queue<char>& );

    

};

#endif // __CONVERTER_HPP__