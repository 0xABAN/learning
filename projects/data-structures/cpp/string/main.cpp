#include "string.h"

#include <iostream>
#include <cstddef>

int main() {
    // 1.) test default init
    String s = "abc";
    String t(s);

    std::size_t i = 0;
    while (t[i] != '\0') {
        std::cout << t[i];
        i++;
    }
}
