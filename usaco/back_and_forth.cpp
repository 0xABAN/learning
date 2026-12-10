#include <bits/stdc++.h> 
using namespace std; 

int n = 10; 
int days = 4; 
vector<vector<int>> perms; 

void search(
    unordered_map<int, int>& barn1, 
    unordered_map<int, int>& barn2, 
    vector<int>& state,  
    bool is_first_barn = true
   ) {
    if(state.size() == days) {
        perms.push_back(state);
        return;
    }

    if(is_first_barn){
        for(auto& [k, v] : barn1) {
            if(v == 0) continue; 

            state.push_back(-1 * k);
            barn1[k]--; 
            barn2[k]++;
            
            search(barn1, barn2, state, not is_first_barn);
            
            state.pop_back();
            barn1[k]++; 
            barn2[k]--;
        }
    } else {
        for(auto& [k, v] : barn2) {
            if(v == 0) continue; 

            state.push_back(1 * k);
            barn1[k]++;
            barn2[k]--; 
            
            search(barn1, barn2, state, not is_first_barn);
            
            state.pop_back();
            barn1[k]--;
            barn2[k]++;
        }
    }
}


int main() {
    unordered_map<int, int> barn1; 
    unordered_map<int, int> barn2; 
    unordered_set<int> seen; 

    for (int i = 0; i < 10; i++) {
        int x; 
        cin >> x;  
        
        barn1[x]++; 
        barn2[x]; 
    }
    
    for(int i = 0; i < 10; i++) {
        int x; 
        cin >> x; 

        barn2[x]++; 
        barn1[x];
    }
    
    vector<int> state; 
    search(barn1, barn2, state);  
    
    for(auto& ops : perms) { 
        int amount = 1'000; // there are 1'000 gallons at first
        
        for(int& x : ops) {
            amount += x; 
        }

        seen.insert(amount); 
    } 

    cout << seen.size(); 
    
    return 0; 
}

