#include<bits/stdc++.h>
using namespace std;

const int N=1e5+5;
int n;
vector<pair<int,int>> res;
bitset<N> du;

signed main(){
    ios::sync_with_stdio(0),cin.tie(0);
    cin>>n;
    cout<<(n+1)/2<<endl;
    for(int i=1;i<=(n+1)/2;i++){
        cout<<i+1<<' '<<min(n,i+(n+1)/2)<<endl;
        res.push_back({i+1,min(n,i+(n+1)/2)});
    }
    string s;cin>>s;
    bitset<N> x,y,qq;
    int l0=0,l1=0;
    for(int i=1;i<=n;i++) qq[i]=du[i]=1;
    for(int i=0;i<s.size();i++){
        while(l0<res[i].first-1) l0++,x[l0]=1;
        while(l1<res[i].second) l1++,y[l1]=1;
        if(s[i]=='0'){
            du&=qq^x^y;
            continue;
        }
        du&=x^y;
    }
    for(int i=1;i<=n;i++) if(du[i]){
        cout<<i<<endl;
        return 0;
    }
    return 0;
} 