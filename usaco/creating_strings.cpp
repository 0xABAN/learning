#include <iostream> 
#include <vector> 
#include <string> 
#include <algorithm> 

using namespace std; 

void search(const string& s, vector<string>& ans, string path, vector<bool>& seen) {
  if(path.size() == s.size()) {
    ans.push_back(path); 
    return;
  }
  
  for(size_t i = 0; i < s.size(); i++){
    if(i > 0 && s[i] == s[i-1] && !seen[i-1]) {
      continue; 
    }
  
    seen[i] = true; 
    search(s, ans, path+s[i], seen); 
    seen[i] = false; 
  }
}

int main() {
  string s; 
  cin >> s; 
  sort(s.begin(), s.end());  
  
  vector<bool> seen(s.size(), false); 
  vector<string> ans; 
  
  search(s, ans, {}, seen);

  cout << ans.size() << '\n'; 
  for(const auto& p : ans) {
    cout << p << '\n'; 
  }
  
  return 0; 
}
