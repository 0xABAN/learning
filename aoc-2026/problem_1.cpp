#include <climits>
#include <unordered_map>
#include <iostream> 

using namespace std; 

int most_common_ids(const unordered_map<int, int>& counts) {
  int first_c = 0, second_c = 0, third_c = 0; 
  int first_v = 1, second_v = 1, third_v = 1; 
  
  for(const auto& [v, c] : counts) {
    if(c > first_c) {
      third_c = second_c; 
      third_v = second_v; 

      second_c = first_c; 
      second_v = first_v; 

      first_c = c; 
      first_v = v; 
    } else if (c > second_c) {
      third_c = second_c;  
      third_v = second_v; 

      second_c = c; 
      second_v = v; 
    } else if (c > third_c) {
      third_c = c; 
      third_v = v; 
    }
  }

  return first_v * second_v * third_v; 
}

int least_common_ids(const unordered_map<int, int>& counts) {
  int first_c = INT_MAX, second_c = INT_MAX, third_c = INT_MAX; 
  int first_v = 1, second_v = 1, third_v = 1; 
  
  for(const auto& [v, c] : counts) {
    if(c < first_c) {
      third_c = second_c; 
      third_v = second_v; 

      second_c = first_c; 
      second_v = first_v; 

      first_c = c; 
      first_v = v; 
    } else if (c < second_c) {
      third_c = second_c;  
      third_v = second_v; 

      second_c = c; 
      second_v = v; 
    } else if (c < third_c) {
      third_c = c; 
      third_v = v; 
    }
  }

  return first_v * second_v * third_v; 
}

int main () {
  unordered_map<int, int> counts; 
  
  int num; 
  while(cin >> num) {
    counts[num]++; 
  }
    
  cout << least_common_ids(counts);  
  return 0; 
}
