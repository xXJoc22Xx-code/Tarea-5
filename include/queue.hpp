#ifndef __QUEUE_HPP__
#define __QUEUE_HPP__

#include <exception>
#include <string>

using namespace std;

// Definicion
template <class T, int ARRAYSIZE = 1024>
class Queue {
private:
    T data[ARRAYSIZE];
    int frontPos;
    int endPos;
    int count; 

    void copyAll(const Queue<T, ARRAYSIZE>& other);

public:
   
    class Exception : public std::exception {
    private:
        std::string msg;
    public:
        Exception() noexcept : msg("Error indefinido") {}
        Exception(const Exception& e) noexcept : msg(e.msg) {}
        Exception(const std::string& ms) : msg(ms) {}
        Exception& operator=(const Exception& e) noexcept { msg = e.msg; return *this; }
        virtual ~Exception() {};
        virtual const char* what() const noexcept { return msg.c_str(); }
    };

    Queue();
    Queue(const Queue<T,ARRAYSIZE>& );
    bool isEmpty() const;
    bool isFull() const;
    void enqueue(const T&);
    T dequeue();
    T& getTop();
    Queue<T,ARRAYSIZE>& operator = (const Queue<T,ARRAYSIZE>&);
};

// Implementacion
template<class T, int ARRAYSIZE>
void Queue<T, ARRAYSIZE>::copyAll(const Queue<T, ARRAYSIZE>& other){
    this->frontPos = other.frontPos;
    this->endPos = other.endPos;
    this->count = other.count;

    for (int i = 0; i < ARRAYSIZE; ++i) {
        this->data[i] = other.data[i];
    }
}


template<class T, int ARRAYSIZE>
Queue<T, ARRAYSIZE>::Queue() : frontPos(0), endPos(0), count(0) {} 

template<class T, int ARRAYSIZE>
bool Queue<T, ARRAYSIZE>::isEmpty() const {
    return count == 0; 
}

template<class T, int ARRAYSIZE>
bool Queue<T, ARRAYSIZE>::isFull() const {
    return count == ARRAYSIZE; // 
}

template<class T, int ARRAYSIZE>
void Queue<T, ARRAYSIZE>::enqueue(const T& e) {
    if (isFull()) {
        throw Exception("Desbordamiento de datos, enqueue");
    }
    data[endPos] = e;
    endPos = (endPos + 1) % ARRAYSIZE; 
    count++;
}

template<class T, int ARRAYSIZE>
T Queue<T, ARRAYSIZE>::dequeue() {
    if (isEmpty()) {
        throw Exception("Insuficiencia de datos, dequeue");
    }
    T result = data[frontPos];
    frontPos = (frontPos + 1) % ARRAYSIZE; 
    count--;
    return result;
}

template<class T, int ARRAYSIZE>
T& Queue<T, ARRAYSIZE>::getTop() {
    if (isEmpty()) { throw Exception("Insuficiencia de datos, getTop"); }
    return data[frontPos];
}

template<class T, int ARRAYSIZE>
Queue<T, ARRAYSIZE>& Queue<T, ARRAYSIZE>::operator=(const Queue<T, ARRAYSIZE>& other) {
    this->copyAll(other);
    
    return *this; 
}
template<class T, int ARRAYSIZE>
Queue<T, ARRAYSIZE>::Queue(const Queue<T, ARRAYSIZE>& other) {
    this->copyAll(other);
}


#endif // __QUEUE_HPP__