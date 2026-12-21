#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN=2000005;
int head[MAXN],nxt[MAXN<<1],to[MAXN<<1],ecnt;
ll a[MAXN];
int stk[MAXN], par[MAXN];
bool vis[MAXN];
inline void add(int u,int v){ to[++ecnt]=v; nxt[ecnt]=head[u]; head[u]=ecnt; }
int main(){
    int T; scanf("%d",&T);
    while(T--){
        int n; scanf("%d",&n);
        ecnt=0;
        for(int i=1;i<=n;i++){ head[i]=0; vis[i]=false; }
        for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
        for(int i=1;i<n;i++){
            int u,v; scanf("%d%d",&u,&v);
            add(u,v); add(v,u);
        }
        ll sum=0;
        int top=0; stk[++top]=1; vis[1]=true; par[1]=0;
        while(top){
            int u=stk[top--];
            for(int e=head[u];e;e=nxt[e]){
                int v=to[e];
                if(!vis[v]){
                    vis[v]=true;
                    par[v]=u;
                    sum+=llabs(a[u]-a[v]);
                    stk[++top]=v;
                }
            }
        }
        printf("%lld\n", sum/2+llabs(a[1]));
    }
    return 0;
}
