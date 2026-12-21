#include<bits/stdc++.h>
#define int long long
using namespace std;
vector<pair<int,int>> reqlist;
signed main(){
    int n;
    cin>>n;
    queue<pair<int,int>> que;
    que.push({1,n});
    while(!que.empty()){
        auto [l,r]=que.front();
        que.pop();
        if(r-l==0)continue;
        reqlist.push_back({l,l+(r-l)/2});
        que.push({l,l+(r-l)/2});
        que.push({l+(r-l)/2+1,r});
    }
    cout<<reqlist.size()<<'\n';
    for(auto [u,v]:reqlist){
        cout<<u<<' '<<v<<'\n';
    }
    fflush(stdout);
    string a;
    cin>>a;
    a=' '+a;
    int cur=1;
    while(cur<a.size()){
        cur=cur*2+(a[cur]=='0');
    }
    cur/=2;
    cout<<reqlist[cur-1].first+(a[cur]=='0');
    fflush(stdout);
}