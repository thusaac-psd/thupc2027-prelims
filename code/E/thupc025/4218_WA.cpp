#include <bits/stdc++.h>
using namespace std;
#define N 100005
int n,vis[N];string s;
vector<pair<int,int>>p;
inline void dfs(int l,int r){
    if(r-l+1<n)p.push_back({l,r});
    if(r-l==0)return;
    if(r-l==1){p.push_back({l,l});return;}
    int mid=(l+r)/2;dfs(l,mid);dfs(mid+1,r);
}
int main(){
    cin>>n;dfs(1,n);
    cout<<p.size()<<'\n';
    for(pair<int,int>x:p)cout<<x.first<<' '<<x.second<<'\n';
    cout.flush();cin>>s;
    for(int i=0;i<(int)p.size();i++){
        if(s[i]=='0'){
            for(int j=p[i].first;j<=p[i].second;j++)vis[j]=1;
        }
        else{
            if(p[i].first==p[i].second){cout<<p[i].first<<'\n';cout.flush();return 0;}
        }
    }
    for(int i=1;i<=n;i++)if(!vis[i])cout<<i<<'\n';
    cout.flush();
    return 0;
}