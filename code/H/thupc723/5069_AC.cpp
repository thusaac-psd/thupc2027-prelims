#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=2e6+5;
int T,n,i,u,v,ecnt,top;
int head[N],to[N<<1],nxt[N<<1],par[N],ord[N];
ll a[N],t1[N],t2[N];
inline void add(int u,int v){
    to[++ecnt]=v;
    nxt[ecnt]=head[u];
    head[u]=ecnt;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin>>T;
    while(T--){
        cin>>n;
        ecnt=0;
        for(i=1;i<=n;i++){
            cin>>a[i];
            head[i]=-1;
        }
        for(i=1;i<n;i++){
            cin>>u>>v;
            add(u,v); add(v,u);
        }
        top=0;
        ord[top++]=1;
        par[1]=0;
        for(i=0;i<top;i++){
            int x=ord[i];
            for(int e=head[x];e!=-1;e=nxt[e]){
                int y=to[e];
                if(y==par[x]) continue;
                par[y]=x;
                ord[top++]=y;
            }
        }
        for(i=n-1;i>=0;i--){
            int x=ord[i];
            ll mx1=0,mx2=0;
            for(int e=head[x];e!=-1;e=nxt[e]){
                int y=to[e];
                if(y==par[x]) continue;
                ll au1=a[y]>0?a[y]:0, au2=a[y]<0?-a[y]:0;
                ll av1=a[x]>0?a[x]:0, av2=a[x]<0?-a[x]:0;
                ll A=au1-av1, B=au2-av2;
                ll P=max(A,B), Q=min(A,B);
                ll L=t1[y]+P, R=t2[y]+Q;
                if(L>mx1){
                    mx2=mx1;
                    mx1=L;
                }
                else if(L>mx2){
                    mx2=L;
                }
                if(R>mx1){
                    mx2=mx1;
                    mx1=R;
                }
                else if(R>mx2){
                    mx2=R;
                }
            }
            t1[x]=mx1;
            t2[x]=mx2;
        }
        ll ans=(a[1]>0?a[1]:-a[1])+t1[1]+t2[1];
        cout<<ans<<'\n';
    }
    return 0;
}