#include <bits/stdc++.h>
using namespace std;

int n = 10; 
unordered_set<int> seen; 

void search(int day, int amount, vector<int>& barn1, vector<int>& barn2) {
    if(day == 4) {
        seen.insert(amount);  
        return;
    }

    bool leaving_barn1 = day % 2 == 0; 
     
    int sign = leaving_barn1 ? -1 : 1; 
    vector<int>& from = is_first_barn ? barn1 : barn2;  
    vector<int>& to = !is_first_barn ? barn2 : barn1;  
    
    for(int i = 0; i < (int) from.size(); i++) {
        int bucket = from[i];
        
        from.erase(from.begin() + i); 
        to.push_back(bucket);  
        amount += sign * bucket;  
        
        search(day+1, _, barn1, barn2); 
    
        to.pop_back(bucket); 
        from.insert(from.begin() + i, bucket); 
        amount -= sign * bucket; 
    }
}

int main() {
    vector<int> barn1(n);
    vector<int> barn2(n); 

    for(auto& x : barn1) cin >> x; 
    for(auto& x : barn2) cin >> x; 
    
    int day = 0; 
    int amount = 1'000; 
    
    search(day, amount, barn1, barn2); 
}
