#include <cstdlib>

class Node {
public: 
    int val = 0;
    Node* next = nullptr; 
    
    Node();
    Node(int v, Node* next)
        : val(v), next(next) {}
};


class Set {
private: 
    std::size_t n_buckets = 1;
    std::size_t n = 0; 
    
    double load_factor = 0; 
    
    Node** container; 

    void rehash();

    int hash(); 
public:   
    Set() 
        : container(new Node*[bucket_size]) {}

    void insert(int v);

    void erase(int v);

    bool contains(int v); 
    
    Node* begin();

    Node* end(); 

    std::size_t size();
    
    std::size_t bucket_count();

    ~Set() {
        // walk through all nodes & delete them manually? 
    }
};
