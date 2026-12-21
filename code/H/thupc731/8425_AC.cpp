#include<bits/stdc++.h>
using namespace std;

using i64=long long;

template<class T=int>
inline T read(){
    T s=0;bool f=false;
    char c=getchar();
    while(!isdigit(c))
        f|=(c=='-'),c=getchar();
    while(isdigit(c))
        s=(s<<3)+(s<<1)+(c^48),c=getchar();
    return f?-s:s;
}

template<class T=int>
inline void write(T x){
    if(x<0)
        x=-x,putchar('-');
    if(x>9)
        write(x/10);
    putchar(x%10+48);
} 

const int N=2e6+5;
vector<int>G[N];
int n,a[N];
i64 ans,f[N];

inline void init(){
    ans=0;
    n=read();
    for(int i=1;i<=n;i++){
        G[i].clear();
        a[i]=read();
        f[i]=abs(a[i]);
        ans=max(ans,2*f[i]);
    }
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        G[u].push_back(v);
        G[v].push_back(u);
    }
}

inline void dfs(int u,int fa){
    for(auto v:G[u])
        if(v!=fa){
            dfs(v,u);
            i64 tmp=f[v]+abs((i64)a[u]-a[v]);
            ans=max(ans,f[u]+tmp);
            f[u]=max(f[u],tmp);
        }
}

inline void work(){
    init();
    dfs(1,0);
    write(ans/2);puts("");
}

int main(){
    int T=read();
    while(T--)work();
    return 0;
}

