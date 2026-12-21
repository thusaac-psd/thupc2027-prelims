#include<bits/stdc++.h>
using namespace std;
const int N=2e3+5,mod=1e9+7;
vector<int>ve[N];
bitset<N>bt[N],tmp;
int a[N],dep[N],f[N][25],k;
void dfs(int u,int fa){
    dep[u]=dep[fa]+1;f[u][0]=fa;
    for(int i=1;i<=20;i++)f[u][i]=f[f[u][i-1]][i-1];
    for(auto v:ve[u]){
        if(v==fa)continue;
        dfs(v,u);
    }
}
int lca(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    for(int i=20;i>=0;i--)if(dep[f[x][i]]>=dep[y])x=f[x][i];
    if(x==y)return x;
    for(int i=20;i>=0;i--)if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
    return f[x][0];
}
int dist(int x,int y){
    int z=lca(x,y);
    return dep[x]+dep[y]-2*dep[z];
}
bool chk(int x,int y){
    return abs(a[x]-a[y])==dist(x,y)+k;
}
void solve(){
    int n;
    scanf("%d %d",&n,&k);
    for(int i=1;i<=n;i++){
        ve[i].clear();
    }
    for(int i=1;i<n;i++){
        int x,y;
        scanf("%d %d",&x,&y);
        ve[x].push_back(y);
        ve[y].push_back(x);
    }
    for(int i=1;i<=n;i++){
        scanf("%d",&a[i]);
    }
    dfs(1,0);
    int ans=n;
    for(int i=1;i<=n;i++){
        bt[i].reset();
        for(int j=i+1;j<=n;j++)if(chk(i,j)){
            bt[i].set(j);
            ans++;
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++)if(bt[i][j]){
            tmp=bt[i]&bt[j];
            ans=(ans+tmp.count())%mod;
            if(tmp.count()>=2){
                for(int ii=j+1;ii<=n;ii++)if(tmp[ii]){
                    for(int jj=ii+1;jj<=n;jj++)if(tmp[jj]){
                        assert((bt[ii]&bt[jj]).count()==0);
                    }
                }
            }
        }
    }
    printf("%d\n",ans);
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--)solve();
    return 0;
}
/*
3
3 0
1 2
2 3
1 2 3
3 1
1 2
2 3
-1 1 2
4 -2
1 2
2 3
2 4
0 1 0 0
*/