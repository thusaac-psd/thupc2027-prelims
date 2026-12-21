#include <bits/stdc++.h>
#include <cassert>
using namespace std;

#define int long long

const int mo=1e9+7,N=3011;

int T,ans,po[N],id[N],p[N],m,vis[N],vt;
int F[N][4][2][2],cnt[N],cntA[N],cntC[N];
int r,n,k,dep[N],a[N],tot;
vector<int> v[N];

inline int get(int x){
    int i=lower_bound(p+1,p+m+1,x)-p;
    if (i<1 || i>m || p[i]!=x) return 0;
    return i;
}

inline void dfs0(int x,int fa){
    if (dep[x]==(-k/2)) ++cnt[id[x]],vis[++vt]=id[x];
    int B=a[x]-dep[x]-k/2;
    B=get(B);
    if (B && id[x]>B) ++cntC[B],vis[++vt]=B;
    B=a[x]+dep[x]+k/2;
    B=get(B);
    if (B && id[x]<B) ++cntA[B],vis[++vt]=B;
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

inline void upd(int &x,int y){x=(x+y)%mo;}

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
        for (int i=1;i<=n;++i) id[i]=get(a[i]);

        if (k<0 && k%2==0){
            static int G[4][2][2];
            for (r=1;r<=n;++r){
                for (int i=1;i<=n;++i) for (int j=0;j<=3;++j) for (int ta=0;ta<=1;++ta) for (int tb=0;tb<=1;++tb) F[i][j][ta][tb]=(j==0 && ta==0 && tb==0?1:0);
                for (int i=1;i<=n;++i) cnt[i]=0;
                for (int y:v[r]){
                    vt=0;
                    dep[y]=1,dfs0(y,r);
                    sort(vis+1,vis+vt+1);
                    vt=unique(vis+1,vis+vt+1)-vis-1;
                    for (int j=1;j<=vt;++j){
                        int col=vis[j],tot=cnt[col],A=cntA[col],C=cntC[col];
                        if (!A && !tot && !C) continue;
                        // cout<<col<<":"<<tot<<' '<<A<<' '<<C<<'\n';
                        memcpy(G,F[col],sizeof(G));
                        for (int T=0;T<=3;++T) for (int ta=0;ta<=1;++ta) for (int tb=0;tb<=1;++tb) if (G[T][ta][tb]){
                            int t=min(3ll,T+1),val=G[T][ta][tb];
                            upd(F[col][t][ta][tb],val*tot);
                            if (!ta) upd(F[col][t][1][tb],val*A);
                            if (!tb) upd(F[col][t][ta][1],val*C);
                        }
                        cnt[col]=cntA[col]=cntC[col]=0;
                    }
                }
                for (int i=1;i<=n;++i) for (int ta=0;ta<=1;++ta) for (int tb=0;tb<=1;++tb) ans=(ans+F[i][3][ta][tb])%mo;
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
1
5 -2
1 2
1 3
1 4
4 5
1 1 1 2 0 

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

3
3 0
1 2
2 3
1 2 3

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