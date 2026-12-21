#include<cstdio>
#include<cmath>
#include<algorithm>
#include<vector>
#define N 2000005
using namespace std;

using ll=long long;
int read() {
    int x=0,t=1; char c=getchar();
    for(;c<'0'||c>'9';c=getchar()) if(c=='-') t=-1;
    for(;c>='0'&&c<='9';c=getchar()) x=x*10+c-'0';
    return x*t;
}
int T,n,a[N],o[N];
ll f[N],g[N],F[N],G[N];
ll ans;
vector<int> e[N];
void dp(int x,int fa) {
    f[x]=g[x]=0; int son=0;
    for(auto y:e[x]) if(y!=fa) {
        dp(y,x),son++;
        if(a[x]>a[y]) {
            ll c=a[x]-a[y];
            g[y]+=c;
            // if(f[y]<=c) {
            //     ans+=f[y];
            //     g[y]+=c-f[y],f[y]=0;
            // } else {
            //     ans+=c;
            //     f[y]-=c;
            // }
        } else {
            ll c=a[y]-a[x];
            f[y]+=c;
            // if(g[y]<=c) {
            //     ans+=g[y];
            //     f[y]+=c-g[y],g[y]=0;
            // } else {
            //     ans+=c;
            //     g[y]-=c;
            // }
        }
        f[x]=max(f[x],f[y]),g[x]=max(g[x],g[y]);
    }
    if(son==0) {
        if(a[x]>0) g[x]=a[x]; else f[x]=-a[x];
    }
    F[x]=f[x],G[x]=g[x];
}
/*
struct dat {
    ll f,g,match;
};
dat dfs(int x,int fa,ll nowf,ll nowg) {
    dat res; ll maxf=-1,maxg=-1,maxf2=-1,maxg2=-1; int posf=0,posg=0,cson=0;
    for(auto y:e[x]) if(y!=fa) {
        cson++;
        if(f[y]>maxf) maxf2=maxf,maxf=f[y],posf=y;
        else if(f[y]>maxf2) maxf2=f[y];
        if(g[y]>maxg) maxg2=maxg,maxg=g[y],posg=y;
        else if(g[y]>maxg2) maxg2=g[y];
    }
    if(cson==0) {
        return a[x]>0?dat{0,a[x],0}:dat{-a[x],0,0};
    }
    nowf=min(nowf,maxf-maxf2),nowg=min(nowg,maxg-maxg2);
    if(posf!=posg) {
        dat sonf=dfs(posf,x,nowf,0),song=dfs(posg,x,0,nowg);
        res.f=sonf.f,res.g=song.g;
        if(a[x]<a[posf]) {
            ll c=a[posf]-a[x];
            res.f=min(res.f+c,nowf);
        }
        if(a[x]>a[posg]) {
            ll c=a[posg]-a[x];
            res.g=min(res.g+c,nowg);
        }
        return res;
    }
    int y=posf; dat son=dfs(y,x,nowf,nowg);
    if(a[x]>a[y]) {
        ll c=min((ll)(a[x]-a[y]),nowg-son.match),cur=min(c,son.f);
        res.match=son.match+cur,res.f=son.f-cur,res.g=min(son.g+c-cur,nowg-res.match);
    } else {
        ll c=min((ll)(a[y]-a[x]),nowf-son.match),cur=min(c,son.g);
        res.match=son.match+cur,res.g=son.g-cur,res.f=min(son.f+c-cur,nowf-res.match);
    }
    return res;
}
*/
ll dfs(int x,int fa,ll nowf,ll nowg,ll lim) {
    ll res=0; ll maxf=-1,maxg=-1,maxf2=-1,maxg2=-1; int posf=0,posg=0,cson=0;
    for(auto y:e[x]) if(y!=fa) {
        // if(a[x]>a[y]) {
        //     res+=cur;
        // } else {
        //     ll c=a[y]-a[x],cur=min(c,G[x]-nowg);
        //     res+=cur;
        // }
        cson++;
        if(f[y]>maxf) maxf2=maxf,maxf=f[y],posf=y;
        else if(f[y]>maxf2) maxf2=f[y];
        if(g[y]>maxg) maxg2=maxg,maxg=g[y],posg=y;
        else if(g[y]>maxg2) maxg2=g[y];
    }
    if(cson==0) return 0;
    lim=min(lim,min(maxf-maxf2,maxg-maxg2));
    if(posf==posg) {
        int y=posf;
        if(a[x]>a[y]) {
            ll c=a[x]-a[y],cur=min(min(c,max(F[y]-nowf,0ll)),lim);
            res+=cur+dfs(y,x,nowf+cur,nowg,lim-cur);
        } else {
            ll c=a[y]-a[x],cur=min(min(c,max(G[y]-nowg,0ll)),lim);
            res+=cur+dfs(y,x,nowf,nowg+cur,lim-cur);
        }
    } else {
        // if(posf!=0&&maxf>maxf2) {
        //     int y=posf;
        //     if(a[x]>a[y]) {
        //         ll c=a[x]-a[y],cur=min(min(c,F[y]-nowf),limf);
        //         res+=cur+dfs(y,x,nowf+cur,nowg,limf-cur,0);
        //     }
        // } else {
        //     int y=posg;
        //     if(a[x]<a[y]) {
        //         ll c=a[y]-a[x],cur=min(min(c,G[y]-nowg),limg);
        //         res+=cur+dfs(y,x,nowf,nowg+cur,0,limg-cur);
        //     }
        // }
    }
    return res;
}
int main() {
    scanf("%d",&T);
    XJX:while(T--) {
        for(int i=0;i<=n;i++) e[i].clear();
        scanf("%d",&n);
        for(int i=1;i<=n;i++) a[i]=read();
        for(int i=1,x,y;i<n;i++) {
            scanf("%d%d",&x,&y);
            e[x].push_back(y),e[y].push_back(x);
        }
        e[0].push_back(1),e[1].push_back(0);
        ans=0,dp(0,-1);
        // printf("%lld %lld\n",F[1],G[1]);
        ans+=f[0]+g[0]-/*dfs(0,-1,2e18,2e18).match*/dfs(0,-1,0,0,2e18);
        printf("%lld\n",ans);
    }
    return 0;
}