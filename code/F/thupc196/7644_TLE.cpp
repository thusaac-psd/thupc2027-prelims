#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+10;
int a[N];
int s;
map<int,vector<int>>mp;
vector<vector<int>>op;//记录一次操作 
bool dfs(){
    if(mp.empty())return 0;
    if(mp.size()==1 && mp.begin()->first==s)return 1;
    auto it=mp.begin();
    int v=it->first;//他的值 
    vector<int>w=it->second;//个数 
    mp.erase(it);
    if(w.size()==1){
        mp[v]=w;
        return 0;
    }
    //2*a+3*b=w.size();
    int l=w.size();
    for(int b=0;b<=l/3;b++){
        if((l-3*b)%2!=0)continue;
        int a=(l-(3*b))/2;
        if((b && s%(3*v)!=0) || (a && s%(2*v)!=0))continue;
        for(int i=0;i<a;i++){
            //w[2*i],w[2*i+1] 合并
            mp[2*v].push_back(min({w[2*i],w[2*i+1]}));
            op.push_back({w[2*i],w[2*i+1]}); 
        }
        for(int i=0;i<b;i++){
            //w[2*a+3*i],w[2*a+3*i+1],w[2*a+3*i+2] 合并 
            mp[3*v].push_back(min({w[2*a+3*i],w[2*a+3*i+1],w[2*a+3*i+2]}));
            op.push_back({w[2*a+3*i],w[2*a+3*i+1],w[2*a+3*i+2]}); 
        }
        if(dfs())return 1;
        for(int i=1;i<=a+b;i++)op.pop_back();
        for(int i=0;i<a;i++){
            mp[2*v].pop_back();
            if(mp[2*v].empty())mp.erase(2*v);//空了就直接删掉即可 
        }
        for(int i=0;i<b;i++){
            mp[3*v].pop_back();
            if(mp[3*v].empty())mp.erase(3*v);
        }
        
    } 
    mp[v]=w;
    return 0;
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin>>t;
    while(t--){
        mp.clear();
        op.clear();
        int n;
        cin>>n;
        s=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            s+=a[i];
            mp[a[i]].push_back(i);
        }
        sort(a+1,a+n+1);
        if(dfs()){
            cout<<"Yes\n";
            for(auto to:op){
                cout<<to.size()<<" ";
                sort(to.begin(),to.end());
                for(auto to2:to)cout<<to2<<" ";
                cout<<"\n";
            }
        }
        else cout<<"No\n";
    }
    return 0;
}