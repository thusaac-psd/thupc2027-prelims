#include<bits/stdc++.h>
using namespace std;
#define int long long 
const int N=2010,mod=1e9+7;
int T,n,k,m,x,a[N],b[N],p[N],d[N][N],vis[N],pw[N],f[N],f_[N],r;
vector<int> e[N],g[N],ext,h;
void bfs(int s){
    queue<int> q;
    for(int i=1;i<=n;i++) d[s][i]=-1;
    q.push(s);d[s][s]=0;
    while(!q.empty()){
        auto u=q.front();q.pop();
        for(auto v:e[u]) if(d[s][v]==-1) d[s][v]=d[s][u]+1,q.push(v);
    }
}
void dfs(int u,int pre,int rt,int dep){
    if(dep>x) return;
    if(dep==x){
        if(g[p[u]].empty()) ext.push_back(u);
        g[p[u]].push_back(rt);return;
    }for(auto v:e[u]) if(v!=pre) dfs(v,u,rt,dep+1);
}
int DFS(int u,int pre){
    int len=1;
    for(auto v:e[u]) if(v!=pre&&a[v]==a[u]+1) len=max(len,DFS(v,u)+1);
    return len;
}
int calc(int u,int pre,int dep){
    int w=0;
    for(auto v:e[u]) if(v!=pre) w+=calc(v,u,dep+1);
    if(a[u]==r+dep) return 2*w+1;
    return w;
}
signed main(){
    ios::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
    for(int i=pw[0]=1;i<N;i++) pw[i]=pw[i-1]*2%mod;
    cin>>T;while(T--){
        cin>>n>>k;
        for(int i=1;i<=n;i++) e[i].clear(),g[i].clear();
        for(int i=1,u,v;i<n;i++) cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
        for(int i=1;i<=n;i++) cin>>a[i],b[i]=a[i];
        sort(b+1,b+1+n);m=unique(b+1,b+1+n)-b-1;for(int i=1;i<=n;i++) p[i]=lower_bound(b+1,b+1+m,a[i])-b;
        for(int i=1;i<=n;i++) bfs(i);
        if(k==0){
            int ans=n;
            for(int i=1;i<=n;i++) {r=a[i];for(auto j:e[i]) (ans+=calc(j,i,1)+mod)%=mod;}
            cout<<ans<<'\n';continue;
        }
        // =1
        int ans=n;
        // =2 
        for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) (ans+=(abs(a[i]-a[j])==d[i][j]+k))%=mod;
        // >=3 ， k为负偶数？
        if(k<0&&k%2==0){
            x=-k/2;
            if(0<x&&x<=n){
                for(int i=1;i<=n;i++){
                    for(auto j:e[i]) dfs(j,i,j,1);
                    for(auto j:ext){
                        for(auto w:g[p[j]]) if((vis[w]++)==0) h.push_back(w);
                        int siz=h.size();
                        f[0]=1;for(int i=1;i<=siz;i++) f[i]=f_[i]=0;
                        for(auto w:h){
                            for(int t=0;t<=siz;t++) f_[t]=f[t];
                            for(int t=1;t<=siz;t++) f_[t]=(f[t]+f[t-1]*vis[w])%mod;
                            for(int t=0;t<=siz;t++) f[t]=f_[t];
                        }
                        for(int t=3;t<=siz;t++) (ans+=f[t])%=mod;
                        for(auto w:h) vis[w]=0;
                        h.clear();g[p[j]].clear();
                    }ext.clear();
                }
            }
        }cout<<ans<<'\n';
    }
}