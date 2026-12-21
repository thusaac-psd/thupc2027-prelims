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
const int maxn=2e6+5,maxm=5005;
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
char c1[maxn],c2[maxn];
ll tot1[26],tot2[26];
inline void solve(){
    scanf("%s",c1+1);
    scanf("%s",c2+1);
    ll n1=strlen(c1+1),n2=strlen(c2+1);
    rep(i,1,n1) tot1[c1[i]-'a']++;
    rep(i,1,n2) tot2[c2[i]-'a']++;
    ll ok=1;
    rep(i,0,25){
        if((tot1[i]&1)!=(tot2[i]&1)) ok=0;
    }
    printf("%lld",ok);
    rep(i,0,25) tot1[i]=tot2[i]=0;
}
int main(){
    ll T=read();
    while(T--) solve();
    return 0;
}

