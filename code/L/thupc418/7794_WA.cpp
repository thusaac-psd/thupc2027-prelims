#include<bits/stdc++.h>
#define ll long long
#define db double
#define fi first
#define se second
#define mp make_pair
#define pii pair<int,int>
using namespace std;
const int maxn=2010,mod=1e9+7;
vector<int> a[maxn];
int b[maxn][maxn],val[maxn];
int n,k;
void sous(int x,int fa,int di,int rt){
    if(di==abs(val[rt]-val[x])-k){
        // cout<<"x="<<x<<" rt="<<rt<<endl;
        b[rt][x]=1;
    }
    for(int y:a[x]){
        if(y==fa)continue;
        sous(y,x,di+1,rt);
    }
}
int c[maxn];
void add(int x,int y){
    while(x<=n){
        c[x]+=y;
        x+=x&(-x);
    }
}
int query(int x){
    int ans=0;
    while(x){
        ans+=c[x];
        x-=x&(-x);
    }
    return ans;
}
int faa[maxn],dfs[maxn],dfss,si[maxn];
int z[maxn],to[maxn];
vector<pii> f;
void sous2(int x,int fa,int di,int rt){
    z[di]=x,dfs[x]=++dfss,faa[x]=fa,si[x]=1;
    if((val[rt]<val[x]||(val[rt]==val[x]&&rt<x))&&b[rt][x]){
        f.push_back(mp(val[x],x));
        if(k)to[x]=z[di+k/2+1];
        else to[x]=z[di+k/2];
        // cout<<"rt="<<rt<<" x="<<x<<" z[di+k/2]="<<z[di+k/2]<<endl;
        // f[z[di+k/2]].push_back(mp(val[x],x));
        // if(k)g[z[di+k/2+1]].push_back(mp(val[x],x));
    }
    for(int y:a[x]){
        if(y==fa)continue;
        sous2(y,x,di+1,rt);
        si[x]+=si[y];
    }
}
ll cf[maxn];
// void sous3(int x,int fa,int cnt,int rt){
//     // cout<<"rt="<<rt<<" val[rt]="<<val[rt]<<" val[x]="<<val[x]<<endl;
//     if((val[rt]<val[x]||(val[rt]==val[x]&&rt<x))&&b[rt][x]){
//         cout<<"rt="<<rt<<" x="<<x<<" cnt="<<cnt<<endl;
//         int st=
//         ans+=cf[cnt];
//     }
//     for(int y:a[x]){
//         if(y==fa)continue;
//         sous3(y,x,cnt+f[x]-g[y],rt);
//     }
// }
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cf[0]=1;
    for(int i=1;i<=maxn-10;++i)cf[i]=(cf[i-1]<<1)%mod;
    int T;
    cin>>T;
    while(T--){
        cin>>n>>k;
        for(int i=1;i<n;++i){
            int x,y;
            cin>>x>>y;
            a[x].push_back(y),a[y].push_back(x);
        }
        for(int i=1;i<=n;++i)cin>>val[i];
        for(int i=1;i<=n;++i){
            sous(i,0,0,i);
        }
        if(k>0){
            int an=n;
            for(int i=1;i<=n;++i)
                for(int j=i+1;j<=n;++j){
                    if(b[i][j]){
                        // cout<<"i="<<i<<" j="<<j<<endl;
                        ++an;
                    }
                }
            cout<<an%mod<<'\n';
        }
        else{
            ll ans=n;
            if(k&1){
                for(int i=1;i<=n;++i)
                    for(int j=i+1;j<=n;++j){
                        if(b[i][j])++ans;
                    }
            }
            else{
                for(int i=1;i<=n;++i){
                    sous2(i,0,0,i);
                    sort(f.begin(),f.end());
                    // cout<<"rt="<<i<<endl;
                    for(pii x:f){
                        int s=query(dfs[x.se]);
                        // cout<<"x.fi="<<x.fi<<" x.se="<<x.se<<" s="<<s<<endl;
                        ans=(ans+cf[s])%mod;
                        if(k){
                            add(dfs[faa[to[x.se]]],1),add(dfs[faa[to[x.se]]]+si[faa[to[x.se]]],-1);
                            add(dfs[to[x.se]],-1),add(dfs[to[x.se]]+si[to[x.se]],1);
                        }
                        else{
                            add(dfs[to[x.se]],1),add(dfs[to[x.se]]+si[to[x.se]],-1);
                        }
                    }
                    f.clear();
                    dfss=0;
                    memset(c,0,sizeof(int)*(n+1));
                    // memset(g,0,sizeof(int)*(n+1));
                }
            }
            cout<<ans%mod<<'\n';
        }
        for(int i=1;i<=n;++i)a[i].clear();
        for(int i=1;i<=n;++i)
            memset(b[i],0,sizeof(int)*(n+1));
    }
    return 0;
}