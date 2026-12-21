#include<bits/stdc++.h>
namespace prework{
    const int SZ=(1<<20);
    char ibf[SZ],*p1,*p2;
    #define vci vector<int>
    #define pb push_back
    #define pii pair<int,int>
    #define ft first
    #define sc second
    #define fr(i,l,r,a...) for(int i=l,##a;i<=r;i++)
    #define gr(i,r,l,a...) for(int i=r,##a;i>=l;i--)
    #ifdef ONLINE_JUDGE
    #define FIO(iname,oname) void(0)
    #else
    #define FIO(iname,oname)\
    if(iname!="stdin") freopen(iname ".in", "r", stdin);\
    if(oname!="stdout") freopen(oname ".out", "w", stdout)
    #endif
    #ifndef LOCAL
    inline char gc(){return p1==p2&&(p2=(p1=ibf)+fread(ibf,1,SZ,stdin),p1==p2)?EOF:*p1++;}
    #elif __linux__
    #define gc getchar_unlocked
    #else
    #define gc _getchar_nolock
    #endif
    inline int read(){
        int x=0;char ch=gc();bool fg=0;
        while(!isdigit(ch)) fg^=(ch=='-'),ch=gc();
        while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch-'0'),ch=gc();
        return fg?~(x-1):x;
    }
}
using namespace std;
using namespace prework;
#define int long long
const int N=2e6+10;
pii f[N];
int T,n,a[N],ans;
vci g[N];
void wrk(pii &x,pii y,pii z,int v){
    v+=y.sc,x.ft=y.sc,v-=z.sc,x.sc=z.sc;
    int va=y.ft-y.sc,vb=z.ft-z.sc,vp;
    if(v>0) vp=min(v,vb),x.sc+=vp,v-=vp,vb-=vp;
    else vp=min(-v,va),x.ft+=vp,v+=vp,va-=vp;
    vp=min(va,vb),va-=vp,vb-=vp;
    x.ft+=vp,x.sc+=vp,ans+=va+vb;
    if(v>=0) x.sc+=v; else x.ft-=v; 
}
void cal(pii &x,int v){
    if(x.ft<v) x.sc=x.ft,x.ft=v;
    else if(x.sc<v) x.sc=v;
}
void dp(int x,int fa){
    pii xa={0,0},xb={0,0};
    for(int v:g[x]) if(v!=fa)
        dp(v,x),cal(xa,f[v].ft),cal(xb,f[v].sc);
    wrk(f[x],xa,xb,a[x]);
}
signed main(){
    cin>>T;
    while(T--){
        cin>>n;
        fr(i,1,n) cin>>a[i];
        fr(i,2,n){
            int x,y;
            cin>>x>>y;
            g[x].pb(y),g[y].pb(x);
        }
        dp(1,0),ans+=f[1].ft+f[1].sc;
        cout<<ans<<'\n',ans=0;
        fr(i,1,n) g[i].clear(),f[i]={0,0};
    }
    return 0;
}