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
int n; LL a[N],fp[N],fn[N],fs[N]; vector<int> e[N];
void dfs1(int u,int Fa){
    LL s=0,mx=0;
    for(int v:e[u]) if(v!=Fa){
        dfs1(v,u);
        fs[v]+=fp[v]+fn[v]; s+=fs[v];
        mx=max(mx,fs[v]);
    }
    if(mx*2<=s) fp[u]+=mx,fn[u]+=mx;
    else fp[u]+=s-mx,fn[u]+=s-mx,fs[u]+=mx-(s-mx);
    if(a[u]>0) fp[u]=max(fp[u],a[u]);
    if(a[u]<0) fn[u]=max(fn[u],-a[u]);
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
