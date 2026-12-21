#include<bits/stdc++.h>
using namespace std;
#define ll long long

int main(){
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while(T--){
        string S, T;
        cin >> S >> T;
        map<char,int> mp;
        for(auto c:S){
            mp[c]^=1;
        }
        for(auto c:T){
            mp[c]^=1;
        }
        int ans=1;
        for(auto [c,v]:mp){
            if(v) ans=0;
        }
        cout << ans;
    }
    cout << '\n';
    return 0;
}
/*
ab
ba


*/