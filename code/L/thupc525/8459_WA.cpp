#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e3+5,mods=1e9+7;
int t,n,k,kk,res,w[N],v[N],fa[N],op,g[N],wz[N],mk[N],gs[N],dep[N],c[N],pw[N];
vector<int>p[N],jl[N],jj[N];
vector<pair<int,int> >e;
void add(int x,int sm){
    while(x<=n){
        c[x]+=sm;
        x+=x&-x;
    }
}
int gets(int x){
    int res=0;
    while(x){
        res+=c[x];
        x-=x&-x;
    }
    return res;
}
void dfs(int x){
    mk[x]=1;
    gs[dep[x]]=x;
    if(op&&k<=dep[x]){
        jl[gs[dep[x]-k]].push_back(x);
        if(k)jj[gs[dep[x]-(k-1)]].push_back(x);
    }
    for(auto c:p[x]){
        if(mk[c])continue;
        fa[c]=x;
        dep[c]=dep[x]+1;
        dfs(c);
    }
    mk[x]=0;
}
void dfs(int rt,int x){
    mk[x]=1;
    if(x>rt&&v[x]-v[rt]==dep[x]+kk){
        if(op)res+=pw[gets(x-1)];
        else res++;
        // cerr<<rt<<" "<<x<<" "<<gets(x)<<endl;
    }
    if(op)for(auto c:jj[x])if(c>rt&&v[c]-v[rt]==dep[c]+kk)add(c,-1);
    if(op)for(auto c:jl[x])if(c>rt&&v[c]-v[rt]==dep[c]+kk)add(c,1);
    for(auto c:p[x]){
        if(mk[c])continue;
        dfs(rt,c);
    }
    if(op)for(auto c:jl[x])if(c>rt&&v[c]-v[rt]==dep[c]+kk)add(c,-1);
    if(op)for(auto c:jj[x])if(c>rt&&v[c]-v[rt]==dep[c]+kk)add(c,1);
    mk[x]=0;
}
signed main(){
    //  freopen("in.txt","r",stdin);
    //   freopen("out.txt","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>t;
    while(t--){
        cin>>n>>k;
        e.clear();
        pw[0]=1;
        for(int i=1;i<=n;i++)pw[i]=pw[i-1]*2%mods;
        for(int i=1;i<=n;i++)p[i].clear(),c[i]=0;
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            e.push_back({x,y});
        }
        for(int i=1;i<=n;i++)cin>>w[i],g[i]=i;
        sort(g+1,g+n+1,[&](int a,int b){
            return w[a]<w[b];
        });
        for(int i=1;i<=n;i++)v[i]=w[g[i]],wz[g[i]]=i;
        for(auto [x,y]:e){
            x=wz[x];y=wz[y];
         //  cerr<<x<<"d"<<y<<endl;
            p[x].push_back(y);
            p[y].push_back(x);
        }
        if(k>0||k%2)op=0;
        else op=1;
        kk=k;
        k=-k/2;
        res=n;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++)jl[j].clear(),jj[j].clear();
            dep[i]=fa[i]=0;
            dfs(i);
            dfs(i,i);
        }
        cout<<res%mods<<"\n";
    }
}