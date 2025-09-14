#ifndef __STACK_HPP__
#define __STACK_HPP__


#include <exception>
#include  <string>

using namespace std;
// Definicion
template <class T, int ArraySize = 1024>
class Stack {
 private:
  T data[ArraySize];
  int top;
  void copyAll(const Stack<T, ArraySize>& other);

 public:
  class Exception : public std::exception {
   private:
    std::string msg;

   public:
    Exception() noexcept : msg("Error indefinido") {}
    Exception(const Exception& e) noexcept : msg(e.msg) {}
    Exception(const std::string& ms) : msg(ms) {}
    Exception& operator=(const Exception& e) noexcept {
      msg = e.msg;
      return *this;
    }
    virtual ~Exception() {};
    virtual const char* what() const noexcept { return msg.c_str(); }
  };

  Stack();
   Stack(const Stack<T, ArraySize>&);

  bool isEmpty() const;
  bool isFull() const;

  void push(const T&);
  void pop();

  T& getTop();

  Stack<T, ArraySize>& operator=(const Stack<T, ArraySize>&);
  
};

// Implementacion

template <class T, int ArraySize>

void Stack<T, ArraySize>::copyAll(const Stack<T, ArraySize>& other) {
  int i(0);
   while (i <= other.top) {
    this->data[i] = other.data[i];
    i++;
  }
  this->top = other.top;
}

template <class T, int ArraySize>
Stack<T, ArraySize>::Stack() : top(-1) {}

template <class T, int ARRAYSIZE>
Stack<T, ARRAYSIZE>::Stack(const Stack<T, ARRAYSIZE>& other) {
  this -> copyAll(other);
}

template <class T, int ArraySize>
bool Stack<T, ArraySize>::isEmpty() const {
  return this -> top == -1;
}

template <class T, int ArraySize>
bool Stack<T, ArraySize>::isFull() const {
  return this -> top == ArraySize - 1;
}

template <class T, int ArraySize>
void Stack<T, ArraySize>::push(const T& e) {
  if (this -> isFull()) {
    throw Exception("Desbordamiento de datos, push");
  }

  this -> top++;


  this -> data[this->top]=e;

}

template <class T, int ArraySize>
void Stack<T, ArraySize>::pop(){
    if (this -> isEmpty()) {
    throw Exception("Insuficiencia de datos, pop");
  }

  this->top--;

}

template <class T, int ArraySize>
T& Stack<T, ArraySize>::getTop(){
    if(this->isEmpty()){
        throw Exception("Insuficiencia de datos, getTop");
    }
    
    return this->data[this->top];
}

template <class T, int ArraySize>
Stack<T, ArraySize>& Stack<T, ArraySize>::operator = (const Stack<T, ArraySize>& other) {
    
    this->copyAll(other);

    return *this;
}

#endif  // __STACK_HPP__