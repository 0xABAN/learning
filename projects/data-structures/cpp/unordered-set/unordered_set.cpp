#include "unordered_set.h"

// node constructors
Node::Node() = default;

Node::Node(int val)
    : val(val) {}

Node::Node(int val, Node* next)
    : val(val), next(next) {}

// set helpers
Node** copy_container(const Set& other) {
    std::size_t n_buckets = other.get_bucket_counts();
    Node** copy = new Node*[n_buckets];

    for (std::size_t i = 0; i < n_buckets; i++) {
        Node** copier = &copy[i]; 
        Node* parent = other.get_container()[i];

        while (parent) {
            *copier = new Node(parent->val);
            
            parent = parent->next;
            copier = &((*copier)->next);
        }
    }

    return copy;
}

// set constructor + destructor 
Set::Set()
    : container(new Node*[n_buckets]) {}

Set::~Set() {
    clear();
    delete[] container;
}

void Set::insert(int val) {
    /*
     * 1.) collect hash & identify bucket
     * 2.) prepend a new node to the respective bucket
     * 3.) resize if load factor (average element in bucket) > 1.0
     * */ 

    if (contains(val)) return;
    
    std::size_t hash = val % n_buckets;
    Node*& head = container[hash];
    head = new Node(val, head);
    
    n++; 
    if (n > n_buckets) resize();
}

void Set::erase(int val) {
    std::size_t hash = val % n_buckets; 
    Node** curr = &container[hash];

    while (*curr) {
        if ((*curr)->val == val) {
            Node* temp = *curr;
            *curr = (*curr)->next;
            
            delete temp;
            return;
        } 

        curr = &((*curr)->next);
    }
    n--;
}

bool Set::contains(int val) const {
    std::size_t hash = val % n_buckets; 
    Node* curr = container[hash];
    
    while (curr) {
        if (curr->val == val) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

void Set::clear() {
    // for every bucket
    // delete each value
    // reset n

    for (std::size_t i = 0; i < n_buckets; i++) {
        Node* curr = container[i];

        while (curr) {
            Node* temp = curr; 

            curr = curr->next;
            delete temp;
        }
    }

    n = 0;
}

void Set::resize() {
    int new_bucket_size = 2 * n_buckets; 
    Node** new_container = new Node*[new_bucket_size];

    for (std::size_t i = 0; i < n_buckets; i++) {
        Node* curr = container[i];

        while (curr) {
            Node* next = curr->next; 

            std::size_t hash = curr->val % new_bucket_size;
            Node*& head = new_container[hash];

            curr->next = head;
            head = curr;

            curr = next; 
        }
    }

    delete[] container;
    container = new_container;
    n_buckets = new_bucket_size;
}

std::size_t Set::size() const {
    return n;
} 

std::size_t Set::get_bucket_counts() const {
    return n_buckets;
} 

Node* Set::get_bucket(std::size_t hash) const {
    return container[hash];
}

Node** Set::get_container() const {
    return container;
}
