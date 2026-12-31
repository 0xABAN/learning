#include <cstddef>

class String {
private:
    char* container;
public:
    // constructors
    String();
    String(const String& other);
    String(const char* other);

    // destructor
    ~String();

    // member functions
    std::size_t size() const;

    // operator overloads
    String& operator=(const String& other);
    String& operator=(const char* other);

    char operator[](std::size_t i) const; 
};
