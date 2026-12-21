#include<bits/stdc++.h>
using namespace std;
namespace IO{
    template<typename T>
    inline void read(T&x){
        x=0;char c=getchar();bool f=0;
        while(!isdigit(c)) c=='-'?f=1:0,c=getchar();
        while(isdigit(c)) x=x*10+c-'0',c=getchar();
        f?x=-x:0;
    }
    template<typename T>
    inline void write(T x){
        if(x==0){putchar('0');return ;}
        x<0?x=-x,putchar('-'):0;short st[50],top=0;
        while(x) st[++top]=x%10,x/=10;
        while(top) putchar(st[top--]+'0');
    }
    inline void read(char&c){c=getchar();while(isspace(c)) c=getchar();}
    inline void write(char c){putchar(c);}
    inline void read(string&s){s.clear();char c;read(c);while(!isspace(c)&&~c) s+=c,c=getchar();}
    inline void write(string s){for(int i=0,len=s.size();i<len;i++) putchar(s[i]);}
    template<typename T>inline void write(T*x){while(*x) putchar(*(x++));}
    template<typename T,typename...T2> inline void read(T&x,T2&...y){read(x),read(y...);}
    template<typename T,typename...T2> inline void write(const T x,const T2...y){write(x),putchar(' '),write(y...),sizeof...(y)==1?putchar('\n'):0;}
}using namespace IO;
template<int mod>struct Modint{
    int z;
    Modint(){z=0;}
    template<typename T>Modint(T x){if(x>=0&&x<mod) z=x;else{z=x%mod;if(z<0) z+=mod;}}
    inline friend Modint operator+(const Modint&a,const Modint&b){Modint ans;((ans.z=a.z+b.z)>=mod)&&(ans.z-=mod);return ans;}
    inline friend Modint operator-(const Modint&a,const Modint&b){Modint ans;((ans.z=a.z-b.z)<0)&&(ans.z+=mod);return ans;}
    inline friend Modint operator*(const Modint&a,const Modint&b){return 1ll*a.z*b.z;}
    inline Modint&operator+=(const Modint&ano){((z+=ano.z)>=mod)&&(z-=mod);return *this;}
    inline Modint&operator-=(const Modint&ano){((z-=ano.z)<0)&&(z+=mod);return *this;}
    inline Modint&operator*=(const Modint&ano){z=1ll*z*ano.z%mod;return *this;}
    inline Modint operator-(){return (z==0)?0:mod-z;}
    inline Modint operator++(int){Modint be;be.z=z;(++z>=mod)&&(z-=mod);return be;}
    inline Modint&operator++(){(++z>=mod)&&(z-=mod);return *this;}
    inline Modint operator--(int){Modint be;be.z=z;(--z<0)&&(z+=mod);return be;}
    inline Modint&operator--(){(--z<0)&&(z+=mod);return *this;}
    inline friend Modint ksm(Modint a,int b){
        Modint ans=1;
        while(b){
            if(b&1) ans*=a;
            a*=a,b>>=1;
        }
        return ans;
    }
    inline friend void read(Modint&x){
        x.z=0;bool f=0;char c=getchar();
        while(!isdigit(c)) f|=(c=='-'),c=getchar();
        while(isdigit(c)) x=x*10+c-'0',c=getchar();
        if(f) x=-x;
    }
    inline friend void write(const Modint&x){write(x.z);}
    inline int getz(){return z;}
};
#define LL long long
const int maxn=2010,mod=1000000007;
#define M Modint<mod>
int n,h,dis[maxn],cnt[maxn],o[maxn],b[maxn],cb[maxn],nwc[maxn],path[maxn];
M ans,pp[maxn],pa[maxn],nwp[maxn];
bool iv[maxn];
LL k,a[maxn];
vector<int>e[maxn];
void dfs1(int u,int rt,int fa=0){
    if(u>rt){
        LL nd=dis[u]+k;
        if(nd>=0&&(LL)abs(a[rt]-a[u])==nd) ans++;
    }
    for(int v:e[u]){
        if(v==fa) continue;
        dis[v]=dis[u]+1,dfs1(v,rt,u);
    }
}
void dfs2(int u,int rt,int fa=0){
    if(u!=rt&&a[u]>a[rt]&&a[u]-a[rt]==dis[u]) ans+=ksm(M(2),cnt[u]-2);
    for(int v:e[u]){
        if(v==fa) continue;
        dis[v]=dis[u]+1;
        cnt[v]=cnt[u];
        if(a[v]-dis[v]==a[rt]) cnt[v]++;
        dfs2(v,rt,u);
    }
}
void dfs3(int u,int l,int fa=0){
    path[dis[u]]=u,iv[u]=0;
    if(u!=l){
        LL df=a[u]-a[l];
        if((a[u]>a[l]||(a[u]==a[l]&&u>l))&&df<=n&&dis[u]==df+2LL*h){
            iv[u]=1;
            o[u]=path[dis[u]-h];
            b[u]=path[dis[u]-h+1];
            cb[b[u]]++;
        }
    }
    for(int v:e[u]){
        if(v==fa) continue;
        dis[v]=dis[u]+1,dfs3(v,l,u);
    }
}
void dfs4(int u,int fa=0){
    pa[u]=1;
    for(int v:e[u]){
        if(v==fa) continue;
        pa[u]*=(1+cb[v]);
    }
    for(int v:e[u]){
        if(v==fa) continue;
        pp[v]=pp[u]*pa[u]*ksm(M(1+cb[v]),mod-2);
        dfs4(v,u);
    }
}
void solve(){
    for(int i=1;i<=n;i++) e[i].clear();
    read(n,k);
    for(int i=1;i<n;i++){
        int u,v;read(u,v);
        e[u].push_back(v),e[v].push_back(u);
    }
    for(int i=1;i<=n;i++) read(a[i]);
    if(k>0||(k<0&&((-k)&1))){
        ans=n;
        for(int i=1;i<=n;i++) dis[i]=0,dfs1(i,i);
        write(ans);
    }
    else if(k==0){
        ans=n;
        for(int i=1;i<=n;i++){
            dis[i]=0,cnt[i]=1;
            dfs2(i,i);
        }
        write(ans);
    }
    else{
        LL t=-k;
        if(t>=n){write(n);return ;}
        h=t/2,ans=n;
        for(int l=1;l<=n;l++){
            for(int i=1;i<=n;i++) cb[i]=0;
            dis[l]=0,dfs3(l,l);
            bool flag=0;
            for(int i=1;i<=n;i++) if(iv[i]){flag=1;break;}
            if(!flag) continue;
            pp[l]=1,dfs4(l);
            for(int i=1;i<=n;i++) nwc[i]=0,nwp[i]=1;
            for(int r=1;r<=n;r++) if(iv[r]){
                int ou=o[r],bu=b[r];
                M wy=nwp[ou]*ksm(M(1+nwc[bu]),mod-2);
                ans+=pp[ou]*wy;
                nwc[bu]++;
                nwp[ou]*=ksm(M(nwc[bu]),mod-2)*(nwc[bu]+1);
            }
        }
        write(ans);
    }
}
signed main(){
    int T;read(T);
    while(T--) solve(),write("\n");
    return 0;
}