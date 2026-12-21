#include<bits/stdc++.h>
using namespace std;
#define rd(i,n) for(int i=0;i<n;i++)
#define rp(i,n) for(int i=1;i<=n;i++)
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define per(i,a,b) for(int i=b;i>=a;i--)
#define vt vector
#define pb push_back
typedef long long ll;
typedef long double ld;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef unsigned long long ull;
const int N=200005;
struct edge{
    int a,b,w,id;
    bool operator <(const edge x){
        return w>x.w;
    }
};
vt<edge>G[N],T[N];
int n,m,s,k,q[N],a,b,vis[N],u1[N],u2[N],qt[N];
int fa[N],deg[N];
inline int find(int x){
    return fa[x]==x?x:fa[x]=find(fa[x]);
}
inline void merge(int x,int y){
    x=find(x),y=find(y);
    if(deg[x]<deg[y])swap(x,y);
    if(deg[x]==deg[y])deg[x]++;
    fa[y]=x;
}
inline void bfs1(){
    rp(i,n)vis[i]=0;
    vis[s]=1,u1[s]=1;
    queue<int>Q;
    Q.push(s);
    while(Q.size()){
        int x=Q.front();
        Q.pop();
        for(auto i:G[x])if(!vis[i.b]){
            vis[i.b]=1;
            u1[i.b]=1;
            Q.push(i.b);
        }
    }
}
inline void bfs2(){
    rp(i,n)vis[i]=0;
    queue<int>Q;
    rp(i,k){
        vis[q[i]]=1,u2[q[i]]=1;
        Q.push(q[i]);
    }
    while(Q.size()){
        int x=Q.front();
        Q.pop();
        for(auto i:T[x])if(!vis[i.b]){
            vis[i.b]=1;
            u2[i.b]=1;
            Q.push(i.b);
        }
    }
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>n>>m;
    rp(i,m){
        edge e;
        cin>>e.a>>e.b>>e.w;
        e.id=i;
        G[e.a].pb(e);
        swap(e.a,e.b);
        T[e.a].pb(e);
    }
    cin>>s>>k;
    rp(i,k){
        cin>>q[i];
        qt[q[i]]=1;
    }
    bfs1();
    bfs2();
    vector<edge>v;
    ll ans=0;
    rp(x,n)for(auto &i:G[x])if(u1[i.a]&&u2[i.a]&&u1[i.b]&&u2[i.b]){
        if(qt[i.a])i.a=n+1;
        if(qt[i.b])i.b=n+1;
        ans+=i.w;
        v.pb(i);
    }
    sort(v.begin(),v.end());
    rp(i,n+1)fa[i]=i;
    for(auto i:v){
//        cout<<i.a<<' '<<i.b<<endl;
        if(find(i.a)!=find(i.b)){
            ans-=i.w;
            merge(i.a,i.b);
        }
    }
    cout<<ans<<'\n';

    return 0;
}