#include <bits/stdc++.h>
using namespace std; 

int m, n; 

int problem_1(const vector<string>& grid) {
  int ans = 0; 
  for(int i = 0; i < m; i++) {
    for(int j = 0; j < n; j++) {
      if(grid[i][j] != '#') {
        continue;
      }
      
      int max_d = min(m - i - 1, n - j - 1); 
      for(int d = 1; d <= max_d; d++) {
        bool top_right = grid[i][j+d] == '#'; 
        bool bottom_right = grid[i+d][j+d] == '#'; 
        bool bottom_left = grid[i+d][j] == '#'; 

        if(top_right && bottom_right && bottom_left) {
          ans++;  
        }
      }
    }
  }
  
  return ans; 
}

int problem_2(const vector<string>& grid) {
  int ans = 0; 
  for(int i = 0; i < m; i++) {
    for(int j = 0; j < n; j++) {
      if(grid[i][j] != '#') {
        continue;
      }

      int max_d = min(m - i - 1, n - j - 1); 
      for(int d = 1; d <= max_d; d++) {
        continue;  
      }
    }
  }

  return ans; 
}

int main() {
  vector<string> grid; 
  string row; 
  while(cin >> row) {
    grid.push_back(row); 
  }

  m = grid.size(); 
  n = grid[0].size(); 

  cout << problem_1(grid); 
  
  return 0 ; 
}
