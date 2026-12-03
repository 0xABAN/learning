#include <cstdint>
#include <vector> 
#include <iostream> 

using namespace std; 

vector<uint8_t> encode(uint32_t num, bool little_endian) {
  vector<uint8_t> bytes(4); 
  
  for(size_t i = 0; i < bytes.size(); i++){
    size_t j = (little_endian) ? i : bytes.size()-i-1; 
    bytes[j] = num % 256;  
    num /= 256; 
  }
  return bytes; 
}

uint32_t decode(const vector<uint8_t>& bytes, bool little_endian) {
  uint32_t num = 0; 
  uint32_t place = 1; 
  
  for(size_t i = 0; i < bytes.size(); i++) {
    size_t j = (little_endian) ? i : bytes.size()-i-1; 
    num += bytes[j] * place; 
    place *= 256;   
  }
  return num; 
}

int main() {
  uint32_t num = 0x12345678;
  bool is_num = decode(encode(num, true), true) == num; 

  cout << is_num; 
  return 0; 
}
