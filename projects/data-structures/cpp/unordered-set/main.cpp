#include <unordered_set>
#include <iostream> 

int main() {
    std::unordered_set<int> set = {1, 2, 3}; 
    std::cout << set.max_bucket_count();
    return 0;
}
