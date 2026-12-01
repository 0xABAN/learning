#include <vector> 
#include <string> 
#include <iostream> 

using namespace std; 


bool is_valid(vector<string>& state, vector<bool> diag1, vector<bool> diag2, vector<bool> col, int r, int c) {
  if(state[r][c] == '*') {
    return false; 
  } 

  if(diag1[7 + r - c] || diag2[r + c] || col[c]) {
    return false; 
  }

  return true;
}

int search(vector<string>& state, vector<bool>& diag1, vector<bool>& diag2, vector<bool>& col, int queens, int r) {
  if(queens == 0) {
    return 1; 
  }
   
  int n = state.size(); 
  int cnt = 0; 
   
  for(int c = 0; c < n; c++) {
    if(is_valid(state, diag1, diag2, col, r, c)) {
      diag1[7 + r - c] = true; 
      diag2[r + c] = true; 
      col[c] = true; 
        
      cnt += search(state, diag1, diag2, col, queens-1, r+1); 

      diag1[7 + r - c] = false; 
      diag2[r + c] = false;  
      col[c] = false; 
    }
  }

  return cnt; 
}

int main() {
  int n = 8; 
  int d_range = 15; 
  
  vector<string> grid(n); 

  vector<bool> diag1(d_range, false); 
  vector<bool> diag2(d_range, false); 
  vector<bool> col(n, false); 
  
  for(auto& s : grid) {
    cin >> s; 
  }

  int ways = search(grid, diag1, diag2, col, n, 0); 
  cout << ways; 
  
  return 0; 
}
