#include<bits/stdc++.h>
#define psb push_back
using namespace std;
typedef long long LL;
inline int read(){
	char ch=getchar();
	while(!isdigit(ch) && ch!='-') ch=getchar();
	int x=0,ff=1; if(ch=='-') ff=-1,ch=getchar();
	while(isdigit(ch)) x=(x<<3) + (x<<1) + (ch^48),ch=getchar();
	return x*ff;
}
const int N=2e6+5;
int n,a[N]; LL fp[N],fn[N],fs[N]; vector<int> e[N];
void dfs1(int u,int Fa){
    if(a[u]>0) fp[u]=a[u];
    else fn[u]=-a[u];
    LL s=0,mx=0,mx2=-1;
    for(int v:e[u]) if(v!=Fa){
        dfs1(v,u);
        LL zp=min(fp[u],fp[v]),zn=min(fn[u],fn[v]);
        fp[v]-=zp; fn[v]-=zn;
        fs[v]+=fp[v]+fn[v];
        s+=fs[v];
        // if(fs[v]>mx) mx2=mx,mx=fs[v];
        // else if(fs[v]>mx2) mx2=fs[v];
        mx=max(mx,fs[v]);
    }
    // cout<<u<<" "<<mx<<" "<<s<<"d\n";
    if(mx*2<=s) fp[u]+=mx,fn[u]+=mx;
    else fp[u]+=s-mx,fn[u]+=s-mx,fs[u]+=mx-(s-mx);
}
void vmain(){
    n=read();
    for(int i=1;i<=n;i++) a[i]=read(),e[i].clear(),fn[i]=fp[i]=fs[i]=0;
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        e[u].psb(v); e[v].psb(u);
    }
    dfs1(1,0);
    printf("%lld\n",fp[1]+fn[1]+fs[1]);
}
int main(){
    int T=read(); while(T--) vmain();
	return 0;
}
/*
g++ b.cpp -o b -Wl,--stack=999999999 -Wall -O2 -std=c++17
.\b.exe <2.in > 2.out
*/
