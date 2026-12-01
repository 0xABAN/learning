#include <bits/stdc++.h>

using namespace std; 

vector<string> COWS{"Beatrice", "Belinda", "Bella", "Bessie", "Betsy", "Blue", "Buttercup", "Sue"};
vector<vector<string>> perms; 
int n = COWS.size(); 

void search(const vector<string>& cows, vector<string> state = {}, vector<bool> used = vector<bool>(8, false)) {
  if(state.size() == n) {
    perms.push_back(state); 
  }

  for(int i = 0; i < n; i++) {
    if(used[i]) {
      continue; 
    }

    used[i] = true; 
    state.push_back(cows[i]); 

    search(cows, state, used); 
    
    // backtracking
    used[i] = false; 
    state.pop_back(); 
  }
}

int main() {
  int t; 
  cin >> t; 
  
  vector<pair<string, string>> constraints; 
  while(t--) {
    string first, second, junk; 
    
    cin >> first >> junk >> junk >> junk >> junk >> second; 
    constraints.push_back({first, second});  
  }

  search(COWS); // generates permuations; 
  
  for(const auto& p : perms) {
    bool valid = true; 
  
    unordered_map<string, int> pos;  
    for(int i = 0; i < n; i++) {
      pos[p[i]] = i; // string, idx
    }

    for(const auto& [cow1, cow2] : constraints) {
      if(abs(pos[cow1] - pos[cow2]) > 1) { 
        valid = false; 
        break; 
      }
    }

    if(valid) {
      for(const auto& c : p) {
        cout << c << "\n"; 
      } 
      return 0; 
    }
  }
}
