#include "vector.h"

#include <cstdlib>
#include <algorithm>

bool Vector::empty() {
    return (n == 0) ? true : false;
}

std::size_t Vector::size() {
    return n;
}

int* Vector::begin() {
    return buf; 
}

int* Vector::end() {
    return buf+n;    
}

void Vector::push_back(int v) {
    if (n+1 > cap) {
        cap = (cap == 0) ? 1 : cap * 2;

        int* tmp = new int[cap];
        std::copy(buf, buf+n, tmp);

        delete[] buf;
        buf = tmp;
    }

    buf[n] = v;
    n++; 
}

void Vector::pop_back() {
    if (empty()) return;

    n--; 
}

int Vector::at(std::size_t i) {
    return *(begin() + i);
}

int Vector::operator[](std::size_t i) {
    return at(i);
}










