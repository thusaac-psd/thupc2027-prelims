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
        bool bz=true;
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