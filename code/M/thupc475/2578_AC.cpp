#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define rep(x,y,z) for(ll x=y;x<=z;x++)
#define rev(x,y,z) for(ll x=y;x>=z;x--)
#define ull unsigned long long
#define lson (p<<1)
#define rson ((p<<1)|1)
#define pb push_back
#define pr pair<ll,ll>
#define ld long double
const int maxn=1e6+5,maxm=5005;
const ll INF=0x7f7f7f7f7f7f7f7f,W=64,P=998244353,P2=1004535809;
//const ll g=3;
ll gi,gi2;
const ld pi=acos(-1);
typedef vector<ll> poly;
inline ll read(){
    ll s=0,f=1;char c=getchar();
    while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
    while(c>='0'&&c<='9'){s=s*10+c-'0';c=getchar();}
    return s*f;
}
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
inline void solve(){
    printf("Mirror\n");
}
int main(){
    solve();
    return 0;
}

