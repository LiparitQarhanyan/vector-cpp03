# Vector<T> — STL-compatible dynamic array in C++03

A fully featured generic dynamic array implemented from scratch in strict C++03.
No STL containers used internally. Built as a self-directed learning project.

## Features

- Template class with full C++03 compliance
- Forward and reverse iterators
- insert() and erase() with iterator support
- Placement new for element construction
- Rule of Three: destructor, copy constructor, assignment operator
- RAII memory management
- Unit tested with GoogleTest
- Build pipeline: .cpp to .ii to .s to .o via Makefile

## Build

g++ -Wall -Wextra -Werror -std=c++03 -o vector_test main_utest.cpp

## Usage example

Vector<int> v;
v.pushBack(1);
v.pushBack(2);
v.pushBack(3);

## Environment

- Linux / Ubuntu
- GCC / g++
- C++03 strict
- GoogleTest
