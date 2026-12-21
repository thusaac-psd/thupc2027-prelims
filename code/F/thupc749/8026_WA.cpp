#include<bits/stdc++.h>
using namespace std;
#define int long long
priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> q;
const int N=2e5+5;
int a[N],tot;
struct node{
    int len;vector<int> v;
}b[N];
unordered_map<int,int> mp;
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int t;cin>>t;
    while(t--){
        int n;cin>>n;mp.clear();
        for(int i=1;i<=tot;i++) b[i].v.clear(),b[i].len=0;
        while(!q.empty()) q.pop();
        tot=0;
        for(int i=1;i<=n;i++) cin>>a[i],q.push({a[i],i}),mp[a[i]]++;
        bool ok=1;
        while(q.size()>1){
            auto [x,idx]=q.top();q.pop();
            auto [y,idy]=q.top();q.pop();
            if(x!=y){ok=0;break;}
            if(q.size()){
                auto [z,idz]=q.top();q.pop();
                if(x==y and y==z and (mp[x]==3||mp[x]>4)) b[++tot].len=3,b[tot].v.push_back(idx),b[tot].v.push_back(idy),b[tot].v.push_back(idz),q.push({3*x,idx}),mp[x]-=3,mp[3*x]++;
                else if(x==y) b[++tot].len=2,b[tot].v.push_back(idx),b[tot].v.push_back(idy),q.push({2*x,idx}),q.push({z,idz}),mp[x]-=2,mp[2*x]++;
            }else b[++tot].len=2,b[tot].v.push_back(idx),b[tot].v.push_back(idy),q.push({2*x,idx}),mp[x]-=2,mp[2*x]++;
        }
        if(!ok) cout<<"No\n";
        else{
            cout<<"Yes\n"<<tot<<"\n";
            for(int i=1;i<=tot;i++){
                cout<<b[i].len<<" ";
                for(int x:b[i].v) cout<<x<<" ";
                cout<<"\n";
            }
        }
    }
    return 0;
}