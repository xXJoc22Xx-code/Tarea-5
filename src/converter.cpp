#include "converter.hpp"
#include <iostream>
#include "queue.hpp"
#include "stack.hpp"

using namespace std;

Converter::Converter() {
  this->precedence = 0;
}

Converter::Converter(const Converter& other) {}

int Converter::getPrecedence(const char& c) const {
  switch (c) {
    case '+':
    case '-':
      return 1;
      break;

    case '*':
    case '/':
      return 2;
      break;

    case '^':
      return 3;

    default:
      return 0;
      break;
  }
}

Queue<char, 1024> Converter::convertToPostfix(Queue<char>& infixQueue) {
  Stack<char, 1024> operatorStack;
  Queue<char, 1024> postfixQueue;

  while (!infixQueue.isEmpty()) {
    char current = infixQueue.getTop();
    infixQueue.dequeue();

    if (current == ' ') {
      continue;
    }
    if (current != '+' and current != '-' and current != '*' and
        current != '/' and current != '^' and current != '(' and
        current != ')') {
      postfixQueue.enqueue(current);
    } else if (current == '(') {
      operatorStack.push(current);
    } else if (current == ')') {
      while (!operatorStack.isEmpty() && operatorStack.getTop() != '(') {
        postfixQueue.enqueue(operatorStack.getTop());
        operatorStack.pop();
      }
      if (!operatorStack.isEmpty()) {
        operatorStack.pop();
      }
    } else {
      while (!operatorStack.isEmpty() && operatorStack.getTop() != '(' && this->getPrecedence(current) <= this->getPrecedence(operatorStack.getTop())) {
        postfixQueue.enqueue(operatorStack.getTop());
        operatorStack.pop();
      }
      operatorStack.push(current);
    }
  }
  while (!operatorStack.isEmpty()) {
    postfixQueue.enqueue(operatorStack.getTop());
    operatorStack.pop();
  }
  return postfixQueue;
}
