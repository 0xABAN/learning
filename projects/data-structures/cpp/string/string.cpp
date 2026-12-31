#include "string.h"
#include <cstddef>

// helpers
char* copy_from_string_obj(const String& other) {
    std::size_t n = other.size();
    char* container = new char[n + 1];

    for (std::size_t i = 0; i < n; i++) {
        container[i] = other[i];
    }
    
    container[n] = '\0';
    return container; // copy that still points to the memory i allocated
}

char* copy_from_string_literal(const char* other) {
    std::size_t n = 0;
    std::size_t i = 0;

    while (other[n] != '\0') {
        n++;
    }

    char* container = new char[n + 1];

    while (other[i] != '\0') {
        container[i] = other[i];
        i++;
    }

    container[n] = '\0';
    return container;
} 

// constructors
String::String()
    : container(new char[1]) {
        container[0] = '\0';
    }

String::String(const String& other)
    : container(copy_from_string_obj(other)) {}

String::String(const char* other)
    : container(copy_from_string_literal(other)) {}

// destructor
String::~String() {
    delete[] container;
}

// member functions
std::size_t String::size() const {
    std::size_t n = 0; 

    while (container[n] != '\0') {
        n++;  
    }
    
    return n; 
}

String& String::operator=(const String& other) {
    delete[] container;
    container = copy_from_string_obj(other);

    return *this;
}

String& String::operator=(const char* other) {
    delete[] container;
    container = copy_from_string_literal(other);

    return *this;
}

char String::operator[](std::size_t i) const {
    return container[i];
}
