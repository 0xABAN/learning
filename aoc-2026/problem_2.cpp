#include <bits/stdc++.h>
using namespace std; 

unordered_map<char, int> pos{{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}}; 
int n = pos.size();

int problem_1(const string& path) {
  int ans = 0; 
  
  char prev = 'r'; 
  for(const auto& curr : path) {
    int pos1 = pos[prev]; 
    int pos2 = pos[curr];
    
    ans += (pos2 - pos1 - 1 + n) % n + 1; 
    prev = curr; 
  }

  return ans; 
}

string problem_2(const string& path) {
  /* pass problem 2 into problem 1 in the "optimal" order
   * (roygbv)
   * */  
  
  unordered_map<char, int> counts; 
  for(const char& c : path) { 
    counts[c]++;  
  }

  string pattern = "rvbgyo"; 
  string optimal = ""; 
  
  for(const char& c : pattern){
    for(int i = 0; i < counts[c]; i++) {
      optimal += c; 
    }
  } 

  return optimal; 
}

int main() {
  string path; 
  cin >> path; 

  cout << problem_1(problem_2(path));   
}
