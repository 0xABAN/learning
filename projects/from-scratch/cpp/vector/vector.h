#pragma once

#include <cstdlib>
#include <initializer_list>
#include <algorithm>

class Vector {
    private:
        std::size_t n;
        std::size_t cap;

        int* buf = nullptr;
    public:
        Vector()
            : n(0), cap(1), buf(new int[cap]) {}
        
        Vector(std::initializer_list<int> data) 
            : n(data.size()), cap(data.size()), buf(new int[cap]){
                
                std::copy(data.begin(), data.end(), buf);
            }

        void push_back(int v);
        
        void pop_back(); 

        int at(std::size_t i); 

        int* begin();
        
        int* end(); 
        
        std::size_t size();

        bool empty(); 

        int operator[](std::size_t i);
        
        ~Vector() {
            delete[] buf;
        }
};
