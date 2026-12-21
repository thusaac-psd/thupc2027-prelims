#include <bits/stdc++.h>
using i64 = long long ; 
const i64 INF =  1e18 ; 
void solve(){
    int n; 
    std::cin >> n ; 
    std::vector<std::pair<int,int>>ans ; 
    for(int i  = 1 ; i  <= (n +1) / 2 ; i++){
        ans.push_back({i,i+ (n-1) / 2}) ; 
    }
    std::cout << ans.size() << '\n' ;  
    for(const auto &[x,y] : ans){
        std::cout << x << ' ' << y << '\n'; 
    }
    std::cout.flush() ; 
    std::string s ; 
    std::cin >> s ; 
    std::vector<int>cek(n + 2,0) ;  
    for(int i = 0 ; i < s.size() ; i++){
        if(s[i] == '0'){
            cek[ans[i].first]-- ; 
            cek[ans[i].second + 1]++ ; 
        }else{
            cek[ans[i].first]++ ; 
            cek[ans[i].second + 1]--; 
        }
    }
    for(int i = 1;  i<= n ; i++){
        cek[i] += cek[i-1] ; 
        // std::cout << cek[i] << ' ' ; 
    }
    int mx = -1 , id = n ; 
    for(int i = 1;  i<= n ; i++){
        if(cek[i] > mx){
            mx = cek[i] ; 
            id = i ; 
         }
    }
    std::cout << id << std::endl ; 
    
}
int main(){
    int t = 1 ; 
    // std::cin >> t ; 
    while(t--){
        solve() ; 
    }
 }