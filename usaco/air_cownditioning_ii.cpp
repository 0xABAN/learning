#include <bits/stdc++.h>
using namespace std; 

int n, m; 

struct cond {
  int begin; 
  int end; 
  int cooling; 
  int cost; 
}; 

struct cow {
  int begin; 
  int end; 
  int cooling; 
}; 
  
vector<vector<cond>> subsets; 

void search(const vector<cond>& conditioners, vector<cond>& state, int i = 0) {
  if(i == m) {
    subsets.push_back(state);  
    return; 
  }

  state.push_back(conditioners[i]); 
  search(conditioners, state, i+1); 
  state.pop_back(); 

  search(conditioners, state, i+1); 
}

int main() {
  cin >> n >> m; 
  
  vector<cow> cows(n); 
  for(auto& c : cows) {
    cin >> c.begin >> c.end >> c.cooling; 
  }

  vector<cond> conditioners(m); 
  for(auto& c : conditioners) {
    cin >> c.begin >> c.end >> c.cooling >> c.cost;
  }
  
  vector<cond> state; 
  search(conditioners, state); 
  
  int ans = INT_MAX;  
  for(const auto& s : subsets) {
    vector<int> barns(100+1, 0); // barns go from 1-100
    int cost = 0;  
    
    for(const auto& c : s) {
      cost += c.cost;  
      for(int i = c.begin; i < c.end+1; i++) {
        barns[i] += c.cooling;  
      }
    }

    if(cost > ans) {
      continue; // even if it's valid it's worse than our best 
    }
    
    bool valid = true; 
    for(const auto& c : cows) {
      for(int i = c.begin; i < c.end+1; i++) {
        if(barns[i] < c.cooling) {
          valid = false;  
          break; 
        }
      }
      if(!valid) {
        break; 
      }
    }

    if(valid) {
      ans = cost; 
    }
  }

  cout << ans; 
  return 0; 
}
