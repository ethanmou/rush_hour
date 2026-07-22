#ifndef STACK_H
#define STACK_H

// Stack wrapper used for board move history.
#include <stdexcept>
#include "llist.h"

template <typename T>
class Stack : private LList<T>
{
public:
    Stack();
    size_t size() const;
    bool empty() const;
    void push(const T& item);
    void pop();
    T const & top() const;
};

template <typename T>
Stack<T>::Stack()
    : LList<T>()
{
}

template <typename T>
size_t Stack<T>::size() const
{
    return LList<T>::size();
}

template <typename T>
bool Stack<T>::empty() const
{
    return LList<T>::empty();
}

template <typename T>
void Stack<T>::push(const T& item)
{
    LList<T>::push_front(item);
}

template <typename T>
void Stack<T>::pop()
{
    if(LList<T>::empty()) {
        throw std::underflow_error("Empty stack");
    }
    LList<T>::remove(0);
}

template <typename T>
T const & Stack<T>::top() const
{
    if(LList<T>::empty()) {
        throw std::underflow_error("Empty stack");
    }
    return LList<T>::operator[](0);
}




#endif
