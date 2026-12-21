#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 2001000;
const int M = 4001000;
int a[N],hd[N],to[M],nx[M],w[N],pa[N],od[N],d0[N],d1[N];
char vs[N];
int ec;
void add(int u,int v) {
    to[ec]=v;
    nx[ec]=hd[u];
    hd[u]=ec++;
    return;
}
int ok(int u,int v){
    if(a[u]==0 && a[v]==0) return 0;
    if(a[u]==0 || a[v]==0) return 1;
    return (a[u]>0 && a[v]<0) || (a[u]<0 && a[v]>0);
}
int T,n;
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
    cin>>T;
    while(T--){
        cin>>n;
        int tot=0;
        for(int i=1;i<=n;++i){
            cin>>a[i];
            tot+=(a[i]>=0?a[i]:-a[i]);
        }
        ec=0;
        for(int i=1;i<=n;++i){
            hd[i]=-1;
        }
        for(int i=1;i<n;++i){
            int u,v;
            scanf("%lld%lld",&u,&v);
            add(u,v);
            add(v,u);
        }
        for(int u=1;u<=n;++u){
            int sum=0,m1=0,m2=0;
            for(int e=hd[u];e!=-1;e=nx[e]){
                int v=to[e];
                if(ok(u,v)){
                    int bv=(a[v]>=0?a[v]:-a[v]);
                    sum+=bv;
                    if(bv>m1){
                        m2=m1;
                        m1=bv;
                    }else if(bv>m2){
                        m2=bv;
                    }
                }
            }
            w[u]=sum-m1-m2;
            if(w[u]<0){
                w[u]=0;
            }
        }
        memset(vs,0,sizeof(char)*(n+1));
        int sav=0;
        for(int rt=1;rt<=n;++rt){
            if(vs[rt]){
                continue;
            }
            int cnt=0;
            od[cnt++]=rt;
            vs[rt]=1;
            pa[rt]=0;
            for(int i=0;i<cnt;++i){
                int u=od[i];
                for(int e=hd[u];e!=-1;e=nx[e]){
                    int v=to[e];
                    if(!vs[v] && ok(u,v)){
                        vs[v]=1;
                        pa[v]=u;
                        od[cnt++]=v;
                    }
                }
            }
            for(int i=cnt-1;i>=0;--i){
                int u=od[i];
                d1[u]=w[u];
                d0[u]=0;
                for(int e=hd[u];e!=-1;e=nx[e]){
                    int v=to[e];
                    if(vs[v] && pa[v]==u){
                        d1[u]+=d0[v];
                        d0[u]+=(d0[v]>d1[v]?d0[v]:d1[v]);
                    }
                }
            }
            int r=od[0];
            sav+=(d0[r]>d1[r]?d0[r]:d1[r]);
        }
        int ans=tot-sav;
        cout<<ans<<'\n';
    }
    return 0;
}