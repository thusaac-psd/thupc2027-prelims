#include <bits/stdc++.h>
#include <cassert>
using namespace std;

#define int long long

const int mo=1e9+7,N=3011;

int T,ans,po[N],id[N],p[N],m,vis[N],vt;
int F[N][4],cnt[N];
int r,n,k,dep[N],a[N],tot;
vector<int> v[N];

inline void dfs0(int x,int fa){
    if (dep[x]==(-k/2)) ++cnt[id[x]],vis[++vt]=id[x];
    for (int y:v[x]) if (y!=fa) dep[y]=dep[x]+1,dfs0(y,x);
}

inline void dfs(int x,int fa){
    if (x>r && dep[x]+k==abs(a[r]-a[x])) ans=(ans+1)%mo;
    for (int y:v[x]) if (y!=fa){
        dep[y]=dep[x]+1;
        int f=(dep[y]==a[y]-a[r]);
        if (f && k==0) ans=(ans+po[tot]-1)%mo;
        tot+=f;
        dfs(y,x);
        tot-=f;
    }
}

signed main(){
    ios::sync_with_stdio(0),cin.tie(0);

    po[0]=1;
    for (int i=1;i<N;++i) po[i]=po[i-1]*2%mo;

    cin>>T;

    while (T--){
        ans=0;

        cin>>n>>k;
        for (int i=0;i<=n+1;++i) v[i].clear();
        for (int i=1;i<n;++i){
            int x,y;
            cin>>x>>y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
        for (int i=1;i<=n;++i) cin>>a[i];

        for (int i=1;i<=n;++i) p[i]=a[i];
        sort(p+1,p+n+1),m=unique(p+1,p+n+1)-p-1;
        for (int i=1;i<=n;++i) id[i]=lower_bound(p+1,p+m+1,a[i])-p;

        if (k<0 && k%2==0){
            for (r=1;r<=n;++r){
                for (int i=1;i<=n;++i) for (int j=0;j<=3;++j) F[i][j]=(j==0?1:0);
                for (int y:v[r]){
                    dep[y]=1,dfs0(y,r);
                    sort(vis+1,vis+vt+1);
                    vt=unique(vis+1,vis+vt+1)-vis-1;
                    for (int j=1;j<=vt;++j){
                        int col=vis[j],tot=cnt[col];
                        F[col][3]=(F[col][3]*(tot+1)+F[col][2]*tot)%mo;
                        F[col][2]=(F[col][2]+F[col][1]*tot)%mo;
                        F[col][1]=(F[col][1]+F[col][0]*tot)%mo;
                        cnt[col]=0;
                    }
                }
                for (int i=1;i<=n;++i) ans=(ans+F[i][3])%mo;
            }
        }

        // cout<<ans<<'\n';

        ans+=n;

        for (r=1;r<=n;++r){
            dep[r]=0;
            dfs(r,0);
        }

        cout<<(ans%mo+mo)%mo<<'\n';
    }
    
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

1
7 -2
1 2
2 3
2 4
2 5
2 6
2 7
3 1 3 3 2 3 3
*/