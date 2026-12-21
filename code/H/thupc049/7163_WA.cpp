#include<bits/stdc++.h>

#define chkmax(a,b) a=std::max(a,b)
#define chkmin(a,b) a=std::min(a,b)
#define int long long

const int N=2000005;

int T;
int n;
int a[N];
std::vector<int> g[N];

int f[N][2];

void pdfs(int u,int fa){
    for(int v:g[u]){
        if(v==fa) continue;
        pdfs(v,u);
    }
    a[u]-=a[fa];
    return;
}

void dp(int u,int fa){
    f[u][0]=f[u][1]=0;
    for(int v:g[u]){
        if(v==fa) continue;
        dp(v,u);
        chkmax(f[u][0],f[v][0]);
        chkmax(f[u][1],f[v][1]);
    }
    if(a[u]>0) f[u][0]+=a[u];
    else f[u][1]-=a[u];
}

int ans=1e18;
void dfs(int u,int fa,int c,int d){
    int tmp=0;
    int nc=c,nd=d;
    int p=f[u][0],q=f[u][1];

    bool neg=false;
    if(a[u]<0){
        a[u]=-a[u];
        neg=true;
        std::swap(nc,nd);
        std::swap(p,q);
    }

    p-=a[u];

    if(nd<p) nc+=nd-p,nd=p;
    tmp+=p; nd-=p;

    if(q<=nc) tmp=tmp+nc+nd+std::max(0ll,a[u]-nd);
    else{
        q-=nc;
        tmp+=nc;
        if(q<=a[u]){
            int l=a[u]-q;
            tmp=tmp+q+nd+std::max(0ll,l-nd);
        }else{
            tmp+=nd+a[u]+2*std::max(0ll,q-a[u]);
        }
    }
    ans=std::min(ans,tmp);

    if(neg) a[u]=-a[u];

    std::pair<int,int> now;
    std::vector<int> ch;
    std::vector<int> ps[2],es[2];
    for(int v:g[u]){
        if(v!=fa) ch.push_back(v);
    }
    if(!ch.size()) return;

    int sz=ch.size();
    ps[0].resize(sz);
    ps[1].resize(sz);
    es[0].resize(sz);
    es[1].resize(sz);
    for(int i=0;i<sz;i++){
        ps[0][i]=es[0][i]=f[ch[i]][0];
        ps[1][i]=es[1][i]=f[ch[i]][1];
    }
    for(int i=1;i<sz;i++){
        ps[0][i]=std::max(ps[0][i],ps[0][i-1]);
        ps[1][i]=std::max(ps[1][i],ps[1][i-1]);
    }
    for(int i=sz-2;i>=0;i--){
        es[0][i]=std::max(es[0][i],es[0][i+1]);
        es[1][i]=std::max(es[1][i],es[1][i+1]);
    }
    if(a[u]>=0) c+=a[u];
    else d-=a[u];
    for(int i=0;i<sz;i++){
        int v0=0,v1=0;
        if(i>0) chkmax(v0,ps[0][i-1]),chkmax(v1,ps[1][i-1]);
        if(i+1<ch.size())
            chkmax(v0,es[0][i+1]),chkmax(v1,es[1][i+1]);
        int z=std::max(v1-c,v0-d);
        z=std::max(z,0ll);
        dfs(ch[i],u,c+z,d+z);
    }

    return;
}

signed main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(0),std::cout.tie(0);

    std::cin>>T;
    while(T--){
        std::cin>>n;
        for(int i=1;i<=n;i++){
            std::cin>>a[i];
            g[i].clear();
        }
        for(int i=1;i<n;i++){
            int u,v; std::cin>>u>>v;
            g[u].push_back(v),g[v].push_back(u);
        }
        ans=1e18;
        pdfs(1,0);
        dp(1,0);
        dfs(1,0,0,0);
        std::cout<<ans<<'\n';
    }

    return 0;
}
