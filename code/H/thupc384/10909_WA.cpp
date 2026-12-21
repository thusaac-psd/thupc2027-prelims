#include <bits/stdc++.h>
using namespace std;
typedef long long LL;

const int N = 2000010;
LL n,a[N],deg[N],s[N],q[N],p[N];
LL d[N],md;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin >> T;
    while(T--){
        cin >> n;
        LL ans = 0, md = 0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            deg[i]=s[i]=d[i]=0;
            p[i]=i;
            ans = max(ans,abs(a[i]));
        }
        for(int i=1,u,v;i<n;i++){
            cin>>u>>v;
            deg[u]++;deg[v]++;
            s[u]^=v;s[v]^=u;
        }
        int l = 0, r = 0, x=1, y=1;
        for(int i=1;i<=n;i++)if(deg[i]==1)q[++r]=i;
        while(l<r){
            int u=q[++l];
            if(!deg[u])continue;
            int v=s[u];
            LL w=abs(a[u]-a[v]);
            if(d[u]+w+d[v]>md){
                md=d[u]+w+d[v];
                x=p[u];y=p[v];
            }
            if(d[u]+w>d[v]){
                d[v]=d[u]+w;
                p[v]=p[u];
            }
            deg[u]=0;
            s[v]^=u;
            if(--deg[v]==1) q[++r]=v;
        }
        ans = max(ans,(md+abs(a[x])+abs(a[y]))/2);
        cout<<ans<<'\n';
    }
}
/*
3
5
2
5
5
4000000000
0
*/
