#include "unordered_set.h"
#include <iostream> 

int main() {
    Set a; 
    
    a.insert(1);
    a.insert(2);
    a.insert(3);
    a.insert(4);
    a.insert(5);
    a.insert(6);
    
    for (std::size_t i = 0; i < a.get_bucket_counts(); i++) {
        Node* curr = a.get_container()[i];
        
        while (curr) {
            std::cout << curr->val << " -> ";
            curr = curr->next;
        }
    }

    return 0;
}
