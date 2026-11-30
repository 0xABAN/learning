#include <iostream> 
#include <vector> 
#include <cmath> 

using namespace std; 

int search(vector<int>& apples, int i, int path1, int path2) {
  if(i == apples.size()) {
    return abs(path1 - path2);  
  }  
  
  int take_path1 = search(apples, i+1, path1 + apples[i], path2); 
  int take_path2 = search(apples, i+1, path1, path2 + apples[i]); 

  return min(take_path1, take_path2); 
}

int main() {
  int n; 
  cin >> n; 

  vector<int> apples(n); 
  for(auto& a : apples) {
    cin >> a; 
  }

  cout << search(apples, 0, 0, 0);
  return 0; 
}
