#include<bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;
const int N=1e3;
string A,B;
map<char,int> ma,mb;
void solve(){
    ma.clear(),mb.clear();
    cin>>A>>B;
    for(char c:A) ma[c]++;
    for(char c:B) mb[c]++;
    for(char i='a';i<='z';i++) 
        if((ma[i]%2)!=(mb[i]%2)){
            cout<<"0";
            return;
        }
    cout<<"1";
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int T;cin>>T;
    while(T--) solve();
    return 0;
}