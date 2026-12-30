#include <cstddef>

class Node {
public:
    int val = 0;
    Node* next = nullptr;

    Node();

    Node(int val);

    Node(int val, Node* next);
};

class Set {
private:
    std::size_t n = 0;
    std::size_t n_buckets = 1;
    
    Node** container = nullptr;

    void resize();
public:
    Set();

    ~Set();
    
    void insert(int val);

    void erase(int val);

    void clear();
    
    bool contains(int val) const;

    std::size_t size() const;

    std::size_t get_bucket_counts() const; 

    Node* get_bucket(std::size_t hash) const;

    Node** get_container() const;
};

Node** copy_container(const Set& other);







