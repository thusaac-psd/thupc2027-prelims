#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=200010;
map<ll,set<int> > g;
struct ansrecord{int typ,x,y,z;}p[N];
ll a[N],cm,sum;
int n,t,as,bs,tot,ft,fid,x,y,z;
bool dfs();
bool t3(ll val,int a3){
    if(a3){
        auto itr=g[val].begin();
        int i1=*(itr++),i2=*(itr++),i3=*itr;
        g[val].erase(i1),g[val].erase(i2),g[val].erase(i3);
        if(!g[val].size())g.erase(val);
        g[val*3].insert(i1);
        p[++tot]={3,i1,i2,i3};
        if(dfs())return 1;
        tot--;
        g[val*3].erase(i1);
        if(!g[val*3].size())g.erase(val*3);
        g[val].insert(i1),g[val].insert(i2),g[val].insert(i3);
    }
    return 0;
}
bool t2(ll val,int a2){
    if(a2){
        auto itr=g[val].begin();
        int i1=*(itr++),i2=*itr;
        g[val].erase(i1),g[val].erase(i2);
        if(!g[val].size())g.erase(val);
        g[val*2].insert(i1);
        p[++tot]={2,i1,i2,0};
        if(dfs())return 1;
        tot--;
        g[val*2].erase(i1);
        if(!g[val*2].size())g.erase(val*2);
        g[val].insert(i1),g[val].insert(i2);
    }
    return 0;
}
bool dfs(){
    auto it=g.begin();
    ll val=it->first,siz=it->second.size();
    if(g.size()==1&&siz==1)return 1;
    else if(siz==1)return 0;
    int a3=0,a2=0;
    if(siz>=3)a3=1;
    if(siz>=2)a2=1;
    if(a3&&a2&&g.count(2*val)&&!g.count(3*val)){
        if(t2(val,a2))return 1;
        if(t3(val,a3))return 1;
    }
    else{
        if(t3(val,a3))return 1;
        if(t2(val,a2))return 1;
    }
    return 0;
}
void solve(){
    g.clear();tot=0;
    scanf("%d",&n);
    for(int i=1;i<=n;++i)scanf("%lld",&a[i]),g[a[i]].insert(i);
    if(dfs()){
        printf("Yes\n%d\n",tot);
        for(int i=1;i<=tot;++i){
            if(p[i].typ==3)printf("3 %d %d %d\n",p[i].x,p[i].y,p[i].z);
            else printf("2 %d %d\n",p[i].x,p[i].y);
        }
    }
    else printf("No\n");
    return;
}
int main(){
    scanf("%d",&t);
    while(t--)solve();
    return 0;
}