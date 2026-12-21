#include<bits/stdc++.h>
using namespace std;
#define int long long
struct DSU{
    vector<int> p,sz;
    vector<char> has;
    DSU(int n):p(n+1),sz(n+1,1),has(n+1,0){
        for(int i=1;i<=n;i++){
            p[i]=i;
        }
    }
    int find(int x){
        return p[x]==x?x:p[x]=find(p[x]);
    }
    bool unite(int a,int b){
        a=find(a);
        b=find(b);
        if(a==b) return 0;
        if(has[a]&&has[b]) return 0;
        if(sz[a]<sz[b]) swap(a,b);
        p[b]=a;
        sz[a]+=sz[b];
        has[a]=has[a]||has[b];
        return 1;
    }
};
bool cmp(const tuple<int,int,int> &a,const tuple<int,int,int> &b){
    return get<0>(a)>get<0>(b);
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n,m;
    cin>>n>>m;
    vector<tuple<int,int,int> > e(m);
    vector<vector<int> > ad(n+1),ra(n+1);
    for(int i=0;i<m;i++){
        int x,y;
        int w;
        cin>>x>>y>>w;
        e[i]={x,y,w};
        ad[x].push_back(y);
        ra[y].push_back(x);
    }
    int s,l;
    cin>>s>>l;
    vector<int> q(l);
    vector<char> is(n+1,0);
    for(int i=0;i<l;i++){
        cin>>q[i];
        is[q[i]]=1;
    }
    vector<char> rs(n+1,0);
    queue<int> qq;
    qq.push(s);
    rs[s]=1;
    while(!qq.empty()){
        int u=qq.front();
        qq.pop();
        for(int v:ad[u]){
            if(!rs[v]){
                rs[v]=1;
                qq.push(v);
            }
        }
    }
    vector<char> rq(n+1,0);
    for(int x:q){
        if(!rq[x]){
            rq[x]=1;
            qq.push(x);
        }
    }
    while(!qq.empty()){
        int u=qq.front();
        qq.pop();
        for(int v:ra[u]){
            if(!rq[v]){
                rq[v]=1;
                qq.push(v);
            }
        }
    }
    vector<char> act(n+1,0);
    for(int i=1;i<=n;i++){
        if(rs[i]&&rq[i]) act[i]=1;
    }
    vector<tuple<int,int,int> >ac;
    for(auto[x,y,w]:e){
        if(act[x]&&act[y]) ac.push_back({w,x,y});
    }
    sort(ac.begin(),ac.end(),cmp);
    DSU dsu(n);
    for(int i=1;i<=n;i++){
        if(act[i]&&is[i]) dsu.has[dsu.find(i)]=1;
    }
    int ans=0;
    for(auto[w,u,v]:ac){
        if(!dsu.unite(u,v)) ans+=w;
    }
    cout<<ans<<endl;
    return 0;
}
