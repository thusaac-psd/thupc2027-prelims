#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll x[15],y[15];
ll chk(ll p,ll q){
    if(!q)return false;
    p=abs(p),q=abs(q);
    return (p%q==0);
}
bool adj(ll x1,ll y1,ll x2,ll y2,ll &xt,ll &yt){
    ll det=(x1*y2-x2*y1),sx=xt*y2-yt*x2,sy=-xt*y1+x1*yt;
    if(!chk(sx,det)||!chk(sy,det))return false;
    xt=sx/det,yt=sy/det;
    return true;
}
ll dis(int u,int v){
    return (x[u]-x[v])*(x[u]-x[v])+(y[u]-y[v])*(y[u]-y[v]);
}
ll p[15],q[15];
int main(){
    int t;
    scanf("%d",&t);
    while(t--){
        for(int i=1;i<=6;++i){
            scanf("%lld%lld",&x[i],&y[i]);
        }
        for(int i=2;i<=6;++i){
            x[i]-=x[1];
            y[i]-=y[1];
        }
        x[1]=y[1]=0;
        p[1]=dis(1,2);
        p[2]=dis(2,3);
        p[3]=dis(1,3);
        q[1]=dis(4,5);
        q[2]=dis(4,6);
        q[3]=dis(5,6);
        sort(p+1,p+4);
        sort(q+1,q+4);
        bool bz=true;
        for(int i=1;i<=3;++i){
            if(p[i]!=q[i])bz=false;
        }
        for(int i=4;i<=6;++i){
            bz&=adj(x[2],y[2],x[3],y[3],x[i],y[i]);
            if(!bz)break;
            if(((x[i]-y[i])%3+3)%3!=i-4){
                bz=false;
                break;
            }
        }
        puts(bz?"YES":"NO");
    }
    return 0;
}