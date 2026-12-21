#include<bits/stdc++.h>
#define int long long
#define mod 1000000007
using namespace std;
int quickpow(int a,int b){
    int ret=1;
    while(b){
        if(b&1) ret=ret*a%mod;
        a=a*a%mod;
        b>>=1;
    }return ret;
}
int n,k,a[2005];
vector<int> e[2005];
int dep[2005],fa[2005];
int f[2005];
void dfs1(int now,int F){
    fa[now]=F;
    dep[now]=dep[F]+(now!=F);
    if(now==F) dep[now]=0;
    for(int u:e[now]){
        if(u==F) continue;
        dfs1(u,now);
    }
}
void dfs2(int now,int F,int P){
    int val=1;
    for(int u:e[now]){
        if(u==F) continue;
        dfs2(u,now,P);
        val+=f[u]-1;
    }val%=mod;
    f[now]=val;
    // if(P==2){
    //     cout<<"lfxxx"<<now<<' '<<dep[now]<<' '<<a[now]-a[P]<<'\n';
    // }
    if((a[now]>a[P]||(a[now]==a[P]&&now>P))&&dep[now]==a[now]-a[P]){
        // cout<<"*"<<P<<' '<<now<<'\n';
        f[now]=f[now]*2%mod;
    }
}
int h;
int as[2005],cnt[2005];vector<int> path;
int inv[2005];
void dfs3(int now,int F){
    fa[now]=F;
    dep[now]=dep[F]+(now!=F);
    if(now==F) dep[now]=0;
    path.push_back(now);

    // cout<<"*"<<path.size()<<' '<<dep[now]<<'\n';
    if(path.size()>=h+1){
        as[now]=path[dep[now]-h+1];
    }
    for(int u:e[now]){
        if(u==F) continue;
        dfs3(u,now);
    }
    path.pop_back();
}
void dfs4(int now,int F){
    int P=1;
    for(int u:e[now]){
        if(u==F) continue;
        dfs4(u,now);
        P=P*(cnt[u]+1)%mod;
    }
    f[now]=P;
    // cout<<P<<' ';
    for(int u:e[now]){
        if(u==F) continue;
        f[now]+=P*inv[cnt[u]+1]%mod*(f[u]-1)%mod;
    }
    f[now]%=mod;
}
void solve(){
    cin>>n>>k;
    for(int i=1;i<n;i++){
        int x,y;cin>>x>>y;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    for(int i=1;i<=n;i++) cin>>a[i];
    if(k>0||(k<0&&(-k)&1)){
        int ans=n;
        for(int s=1;s<=n;s++){
            dfs1(s,s);
            for(int t=s+1;t<=n;t++){
                if(abs(a[s]-a[t])==dep[t]+k){
                    ans++;
                }
            }
        }
        ans%=mod;
        cout<<ans<<'\n';
    }else if(k==0){
        int ans=0;
        for(int p=1;p<=n;p++){
            dfs1(p,p);
            dfs2(p,p,p);
            ans+=f[p];
            // cout<<p<<' '<<f[p]<<'\n';
        }ans%=mod;
        cout<<ans<<'\n';
    }else{
        h=-k/2;
        if(2*h>n-1){
            cout<<n<<'\n';
        }else{
            int ans=0;
            for(int p=1;p<=n;p++){
                path.clear();
                for(int i=1;i<=n;i++){
                    cnt[i]=0;
                    as[i]=-4587;
                }
                dfs3(p,p);
                for(int i=1;i<=n;i++){
                    if(i==p||a[i]<a[p]) continue;
                    if(a[i]==a[p]&&i<p) continue;
                    if(as[i]==-1) continue;
                    if(dep[i]==a[i]-a[p]-k){
                        cnt[as[i]]++;
                    }
                }
                dfs4(p,p);
                ans+=f[p];
                ans%=mod;
            }
            cout<<ans<<'\n';
        }
    }

    for(int i=1;i<=n;i++){
        e[i].clear();
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    for(int i=1;i<=2000;i++) inv[i]=quickpow(i,mod-2);
    int tt;cin>>tt;
    while(tt--) solve();
}
/*
1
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