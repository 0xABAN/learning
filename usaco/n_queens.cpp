#include <vector> 
#include <string> 
#include <iostream> 

using namespace std; 

bool is_valid(const vector<string>& state, int r = 0, int c = 0) {
  if(state[r][c] == '*') {
    // cannot start on an obstacle
    return false; 
  }
  
  int n = state.size(); 
  for(int i = 0; i < n; i++) {
    if(state[i][c] == 'q' || state[r][i] == 'q'){
      return false;  
    }

    int c1 = c - r + i; 
    int c2 = r + c - i; 

    if(c1 >= 0 && c1 < n && state[i][c1] == 'q') {
      return false; 
    }
    if(c2 >= 0 && c2 < n && state[i][c2] == 'q') {
      return false; 
    }
  }
  
  return true; 
}

int search(vector<string>& state, int queens, int r) {
  if(queens == 0) {
    return 1; 
  }
  
  int n = state.size(); 
  int cnt = 0; 
  
  for(int c = 0; c < n; c++) {
    if(is_valid(state, r, c)) {
      state[r][c] = 'q'; 
      cnt += search(state, queens-1, r+1); 
      state[r][c] = '.'; 
    }
  }

  return cnt; 
}

int main() {
  vector<string> grid(8); 
  for(auto& s : grid) {
    cin >> s; 
  } 
  
  int ways = search(grid, 8, 0); 
  cout << ways; 
  
  return 0; 
}
