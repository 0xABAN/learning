#include "vector.h"
#include <iostream>
#include <vector>


int main() {
    std::vector<int> v;
    
    for(int i = 0; i < 10; i++) {
        v.push_back(0);
        std::cout << v.capacity() << std::endl;
    }
    return 0; 
}
