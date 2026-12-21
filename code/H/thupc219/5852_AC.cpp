#include <iostream>
#include <vector>
using namespace std;

const int maxn=2000005;
vector<int>G[maxn];
int T,n,u,v;
long long ab(long long x){
    return x<0?-x:x;
}
int read(){
    int s=0,f=1;char c=getchar();
    while (c<'0'||c>'9'){if (c=='-'){f=-1;}c=getchar();}
    while (c>='0'&&c<='9'){
        s=s*10+c-'0';c=getchar();
    }
    return s*f;
}
const long long INF=(1ll<<60);
long long ans,a[maxn],f[maxn];
void solve(int u,int fa){
    int sz=G[u].size();
    long long lstmax=-INF;
    for (int i=0;i<sz;i++){
        int v=G[u][i];
        if (v!=fa){
            long long w=ab(a[v]-a[u]);
            solve(v,u);
            ans=max(ans,f[v]+w+lstmax);
            lstmax=max(lstmax,f[v]+w);
        }
    }
    f[u]=max(f[u],lstmax);
    ans=max(ans,f[u]+ab(a[u]));
}
int main()
{
    T=read();
    while (T--){
        n=read();
        for (int i=1;i<=n;i++){G[i].clear();a[i]=read();f[i]=ab(a[i]);}
        for (int i=1;i<n;i++){
            u=read();v=read();G[u].push_back(v);G[v].push_back(u);
        }
        ans=0;solve(1,0);
        cout<<(ans+1)/2<<endl;
    }
}