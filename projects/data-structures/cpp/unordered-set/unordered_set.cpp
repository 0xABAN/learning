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

bool Set::contains(int val) {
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
    delete[] container;
    
    n = 0;
}

void Set::resize() {
    /*
     * create a new container
     * move all existing entries to this new container
     * clear container
     *
     * TODO:  
     *  - move the existing values, don't clear()
     *  
     * */

    std::size_t doubled_buckets = n_buckets * 2;
    std::size_t total = n;
    Node** resized_container = new Node*[doubled_buckets];

    for (std::size_t i = 0; i < n_buckets; i++) {
        Node* curr = container[i];
while (curr) {
            // identify new bucket + prepend to it
            std::size_t hash = curr->val % doubled_buckets;
            Node*& head = resized_container[hash];
            head = new Node(curr->val, head);
                
            curr = curr->next; 
        }
    }

    // removes items from old container
    clear();
    
    n = total;
    n_buckets = doubled_buckets;
    container = resized_container;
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
