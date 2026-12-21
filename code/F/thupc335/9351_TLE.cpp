#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=200010;
map<ll,set<int> > g;
struct ansrecord{int typ,x,y,z;}p[N];
ll a[N],cm,sum;
int n,t,as,bs,tot,ft,fid,x,y,z;
bool dfs();
bool p3(ll val,int siz){
    if(siz%3==0){
        int t=tot;
        while(siz){
            auto itr=g[val].begin();
            int i1=*(itr++),i2=*(itr++),i3=*itr;
            g[val].erase(i1),g[val].erase(i2),g[val].erase(i3);
            g[val*3].insert(i1);
            p[++tot]={3,i1,i2,i3};
            siz-=3;
        }
        g.erase(val);
        if(dfs())return 1;
        while(tot>t){
            if(p[tot].typ==3){
                g[val*3].erase(p[tot].x);
                g[val].insert(p[tot].x),g[val].insert(p[tot].y),g[val].insert(p[tot].z);
            }
            else{
                g[val*2].erase(p[tot].x);
                g[val].insert(p[tot].x),g[val].insert(p[tot].y);
            }
            tot--;
        }
        if(!g[val*3].size())g.erase(val*3);
        if(!g[val*2].size())g.erase(val*2);
    }
    else if(siz%3==1){
        int t=tot;
        for(int i=1;i<=2;++i){
            auto itr=g[val].begin();
            int i1=*(itr++),i2=*itr;
            g[val].erase(i1),g[val].erase(i2);
            g[val*2].insert(i1);
            p[++tot]={2,i1,i2,0};
        }
        siz-=4;
        while(siz){
            auto itr=g[val].begin();
            int i1=*(itr++),i2=*(itr++),i3=*itr;
            g[val].erase(i1),g[val].erase(i2),g[val].erase(i3);
            g[val*3].insert(i1);
            p[++tot]={3,i1,i2,i3};
            siz-=3;
        }
        g.erase(val);
        if(dfs())return 1;
        while(tot>t){
            if(p[tot].typ==3){
                g[val*3].erase(p[tot].x);
                g[val].insert(p[tot].x),g[val].insert(p[tot].y),g[val].insert(p[tot].z);
            }
            else{
                g[val*2].erase(p[tot].x);
                g[val].insert(p[tot].x),g[val].insert(p[tot].y);
            }
            tot--;
        }
        if(!g[val*3].size())g.erase(val*3);
        if(!g[val*2].size())g.erase(val*2);
    }
    else{
        int t=tot;
        auto itr=g[val].begin();
        int i1=*(itr++),i2=*itr;
        g[val].erase(i1),g[val].erase(i2);
        g[val*2].insert(i1);
        p[++tot]={2,i1,i2,0};
        siz-=2;
        while(siz){
            auto itr=g[val].begin();
            int i1=*(itr++),i2=*(itr++),i3=*itr;
            g[val].erase(i1),g[val].erase(i2),g[val].erase(i3);
            g[val*3].insert(i1);
            p[++tot]={3,i1,i2,i3};
            siz-=3;
        }
        g.erase(val);
        if(dfs())return 1;
        while(tot>t){
            if(p[tot].typ==3){
                g[val*3].erase(p[tot].x);
                g[val].insert(p[tot].x),g[val].insert(p[tot].y),g[val].insert(p[tot].z);
            }
            else{
                g[val*2].erase(p[tot].x);
                g[val].insert(p[tot].x),g[val].insert(p[tot].y);
            }
            tot--;
        }
        if(!g[val*3].size())g.erase(val*3);
        if(!g[val*2].size())g.erase(val*2);
    }
}
bool p2(ll val,int sz){
if(sz%2==0){
        int t=tot;
        while(sz){
            auto itr=g[val].begin();
            int i1=*(itr++),i2=*itr;
            g[val].erase(i1),g[val].erase(i2);
            g[val*2].insert(i1);
            p[++tot]={2,i1,i2,0};
            sz-=2;
        }
        g.erase(val);
        if(dfs())return 1;
        while(tot>t){
            if(p[tot].typ==3){
                g[val*3].erase(p[tot].x);
                g[val].insert(p[tot].x),g[val].insert(p[tot].y),g[val].insert(p[tot].z);
            }
            else{
                g[val*2].erase(p[tot].x);
                g[val].insert(p[tot].x),g[val].insert(p[tot].y);
            }
            tot--;
        }
        if(!g[val*3].size())g.erase(val*3);
        if(!g[val*2].size())g.erase(val*2);
    }
    else{
        int t=tot;
        auto itr=g[val].begin();
        int i1=*(itr++),i2=*(itr++),i3=*itr;
        g[val].erase(i1),g[val].erase(i2),g[val].erase(i3);
        g[val*3].insert(i1);
        p[++tot]={3,i1,i2,i3};
        sz-=3;
        while(sz){
            auto itr=g[val].begin();
            int i1=*(itr++),i2=*(itr++);
            g[val].erase(i1),g[val].erase(i2);
            g[val*2].insert(i1);
            p[++tot]={2,i1,i2,0};
            sz-=2;
        }
        g.erase(val);
        if(dfs())return 1;
        while(tot>t){
            if(p[tot].typ==3){
                g[val*3].erase(p[tot].x);
                g[val].insert(p[tot].x),g[val].insert(p[tot].y),g[val].insert(p[tot].z);
            }
            else{
                g[val*2].erase(p[tot].x);
                g[val].insert(p[tot].x),g[val].insert(p[tot].y);
            }
            tot--;
        }
        if(!g[val*3].size())g.erase(val*3);
        if(!g[val*2].size())g.erase(val*2);
    }
}
bool dfs(){
    auto it=g.begin();
    ll val=it->first,siz=it->second.size(),sz=siz;
    if(g.size()==1&&siz==1)return 1;
    else if(siz==1)return 0;
    if(g.count(2*val)&&!g.count(3*val)){
        if(p2(val,siz))return 1;
        //if(p3(val,siz))return 1;
    }
    else{
        if(p3(val,siz))return 1;
        //if(p2(val,siz))return 1;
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