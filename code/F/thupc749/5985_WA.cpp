#include<bits/stdc++.h>
using namespace std;
#define int long long
priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> q;
const int N=2e5+5;
int a[N],tot;
struct node{
    int len;vector<int> v;
}b[N];
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int t;cin>>t;
    while(t--){
        int n;cin>>n;
        for(int i=1;i<=tot;i++) b[i].v.clear();
        while(!q.empty()) q.pop();
        tot=0;
        for(int i=1;i<=n;i++) cin>>a[i],q.push({a[i],i});
        bool ok=1;
        while(q.size()>1){
            auto [x,idx]=q.top();q.pop();
            auto [y,idy]=q.top();q.pop();
            if(x!=y){ok=0;break;}
            if(q.size()){
                auto [z,idz]=q.top();q.pop();
                if(x==y and y==z) b[++tot].len=3,b[tot].v.push_back(idx),b[tot].v.push_back(idy),b[tot].v.push_back(idz),q.push({3*x,idx});
                else if(x==y) b[++tot].len=2,b[tot].v.push_back(idx),b[tot].v.push_back(idy),q.push({2*x,idx}),q.push({z,idz});
            }else b[++tot].len=2,b[tot].v.push_back(idx),b[tot].v.push_back(idy),q.push({2*x,idx});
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