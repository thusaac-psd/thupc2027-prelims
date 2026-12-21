#include<bits/stdc++.h>
using namespace std;
using ll = long long;
#define endl "\n"
const ll mod = 1e9+7;
const ll base = 9999971;
#define int ll
inline void solve(){
    string s1,s2;
    cin>>s1>>s2;
    //cout<<1<<endl;
    vector<int>a1(30,0),a2(30,0);
    for(int i=0;i<s1.size();i++){
        a1[s1[i]-'a']++;
    }
    for(int i=0;i<s2.size();i++){
        a2[s2[i]-'a']++;
    }
    for(int i=0;i<30;i++){
        if(a1[i]%2){
            if(a1[i]%2!=a2[i]%2){
                cout<<0;
                return;
            }
        }
        if(a2[i]%2){
            if(a1[i]%2!=a2[i]%2){
                cout<<0;
                return;
            }
        }
    }
    cout<<1;
}
signed main(){
    cin.tie(nullptr)->sync_with_stdio(false);
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}