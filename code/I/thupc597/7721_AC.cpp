#include<bits/stdc++.h>
#define ll long long
#define ld long double
// #define __int128 long long
using namespace std;

const int N=5e5+5,M=3e3+5,B=80,mod=1e9+7;
const int base1=133,mod1=998244353,base2=89,mod2=1e9+7;
const ld eps=1e-10;
const int inf=1e9;
const ll lim=1e11;
// const ll inf=1e18;
int T;
pair<ll,ll> p[7];
int solve(){
    ll  a1=p[2].first+p[3].first-2*p[1].first,
        b1=p[2].second+p[3].second-2*p[1].second,
        a2=p[1].first+p[3].first-2*p[2].first,
        b2=p[1].second+p[3].second-2*p[2].second;
    // cout<<a1<<" "<<b1<<" "<<a2<<" "<<b2<<endl;
    ll u=p[1].first,v=p[1].second,
        u_=p[4].first,v_=p[4].second;
    __int128 k1=1ll*(u_-u)*b1-1ll*(v_-v)*a1,k2=1ll*a2*b1-1ll*a1*b2;
    if(k1%k2!=0) return 0;
    __int128 y=k1/k2;
    k1=1ll*(u_-u)*b2-1ll*(v_-v)*a2,k2=1ll*a1*b2-1ll*a2*b1;
    if(k1%k2!=0) return 0;
    __int128 x=k1/k2;
    // cout<<"dick "<<x<<" "<<y<<endl;
    __int128 fx=p[2].first+x*a1+y*a2,fy=p[2].second+x*b1+y*b2;
    if(fx!=p[5].first||fy!=p[5].second) return 0;
    fx=p[3].first+x*a1+y*a2,fy=p[3].second+x*b1+y*b2;
    if(fx!=p[6].first||fy!=p[6].second) return 0;
    return 1;
}
void trans(int id){
    int w1,w2;
    if(id==1) w1=2,w2=3;
    if(id==2) w1=1,w2=3;
    if(id==3) w1=1,w2=2;
    p[id].first=p[w1].first+p[w2].first-p[id].first;
    p[id].second=p[w1].second+p[w2].second-p[id].second;
}
int main(){
    scanf("%d",&T);
    while(T--){
        for(int i=1;i<=6;i++)
            scanf("%lld%lld",&p[i].first,&p[i].second);
        int res=solve();
        trans(1);
        res|=solve();
        trans(2);
        res|=solve();
        trans(1);
        res|=solve();
        trans(2);
        res|=solve();
        trans(1);
        res|=solve();
        if(res) printf("Yes\n");
        else printf("No\n");
    }
    return 0;
}
