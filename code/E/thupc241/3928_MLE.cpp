#include<bits/stdc++.h>
using namespace std;

const int N=1e5+5;
int n;
vector<pair<int,int>> res;
bitset<N> b[N],du;

signed main(){
    ios::sync_with_stdio(0),cin.tie(0);
    cin>>n;
    cout<<(n+1)/2<<endl;
    for(int i=1;i<=(n+1)/2;i++){
        cout<<i+1<<' '<<min(n,i+(n+1)/2)<<endl;
        res.push_back({i+1,min(n,i+(n+1)/2)});
    }
    string s;cin>>s;
    for(int i=1;i<=n;i++) b[i]=b[i-1],b[i][i]=1,du[i]=1;
    for(int i=0;i<s.size();i++){
        if(s[i]=='0'){
            du&=b[n]^b[res[i].second]^b[res[i].first-1];
            continue;
        }
        du&=b[res[i].second]^b[res[i].first-1];

    }
    for(int i=1;i<=n;i++) if(du[i]){
        cout<<i<<endl;
        return 0;
    }
    return 0;
} 