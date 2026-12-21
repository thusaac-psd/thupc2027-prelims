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
ll n;
char s[maxn];
ll x,y,x2,y2,x3,y3;
ll u,v,u2,v2,u3,v3;
inline void exgcd(__int128 &x,__int128 &y,__int128 a,__int128 b){
    if(b==0){x=1,y=0;return ;}
    exgcd(x,y,b,a%b);
    ll c=x;x=y;y=c-(a/b)*x;
}
inline ll lcm(ll x,ll y){
    if(x==0||y==0) return max(x,y); 
    return x/gcd(x,y)*y;
}
inline void solve(){
    //printf("%lld\n",gcd(6,-4));
    x=read(),y=read(),x2=read(),y2=read(),x3=read(),y3=read();
    u=read(),v=read(),u2=read(),v2=read(),u3=read(),v3=read();
    ll dx1=x3-x+x2,dy1=y3-y+y2;
    ll dx2=x3-x2+x3,dy2=y3-y2+y3;
    ll ddx=dx1-x,ddy=dy1-y;
    ll ddx2=dx2-x,ddy2=dy2-y;
    if(u-x<0) ddx=-ddx,ddx2=-ddx2;
    if(v-y<0) ddy=-ddy,ddy2=-ddy2;
    //printf("%lld %lld\n",ddx,ddx2);
    //;ddx=abs(ddx),ddy=abs(ddy);
    //ddx2=abs(ddx2),ddy2=abs(ddy2);
    if(ddx==0&&ddx2==0){
        if(abs(u-x)!=0) return printf("No\n"),void();
        if(!((gcd(abs(ddy),abs(ddy2))==0&&abs(v-y)==0)||(gcd(abs(ddy),abs(ddy2))!=0&&(abs(v-y)%gcd(abs(ddy),abs(ddy2))==0)))) return printf("No\n"),void();
    }else if(ddy==0&&ddy2==0){
        if(abs(v-y)!=0) return printf("No\n"),void();
        if(!((gcd(abs(ddx),abs(ddx2))==0&&abs(u-x)==0)||(gcd(abs(ddx),abs(ddx2))!=0&&(abs(x-u)%gcd(abs(ddx),abs(ddx2))==0)))) return printf("No\n"),void();
    }
    else {
        ll delta=abs(u-x),qwq=gcd(abs(ddx),abs(ddx2)),awa=gcd(abs(ddy),abs(ddy2));
        if(delta%qwq!=0) return printf("No\n"),void();
        //if(abs(v-y)%awa!=0) return printf("No\n"),void();
        //printf("awa");
        __int128 k1,k2,q1,q2;
        
        exgcd(k1,k2,abs(ddx),abs(ddx2));
        if(ddx<0) k1=-k1;
        if(ddx2<0) k2=-k2;
        //printf("qwa %lld %lld\n",k1,k2);
        k1*=delta/qwq;k2*=delta/qwq;
        //exgcd(q1,q2,ddy,ddy2);
        //ll delta2=abs(v-y);
        //q1*=delta2/awa,q2*=delta2/awa;
        //ll tmp=lcm()
        //printf("qwq %lld %lld\n",ddx,ddy);
        //printf("awa %lld %lld\n",ddx2,ddy2);

        __int128 tmp=lcm(abs(ddx),abs(ddx2));
        __int128 z1=(ddx!=0)?(tmp/ddx):1,z2=(ddx2!=0)?(tmp/ddx2):1;
        z2=-z2;
        __int128 val=abs(v-y)-k1*(__int128)ddy-k2*(__int128)ddy2;
        //printf("qwa %lld %lld %lld %lld\n",k1,k2,val,z1*ddy+z2*ddy2);
        if(ddx==0||ddx2==0){
            if(ddx==0){
                __int128 tmp=abs(v-y)-k2*ddy2;
                if(!(tmp==0&&ddy==0||ddy!=0&&tmp%ddy==0)) return printf("No\n"),void();
            }else{
                __int128 tmp=abs(v-y)-k1*ddy;
                if(!(tmp==0&&ddy2==0||ddy2!=0&&tmp%ddy2==0)) return printf("No\n"),void();
            }
            //if(k1*ddy+k2*ddy2!=abs(v-y)) return printf("No\n"),void();
        }
        else{
            if(!(((__int128)z1*ddy+(__int128)z2*ddy2==0&&val==0)||(((__int128)z1*ddy+(__int128)z2*ddy2)!=0)&&((val%((__int128)z1*ddy+(__int128)z2*ddy2)==0)))) return printf("No\n"),void();
        }
        
        
        /*if(gcd(abs(z1*ddy),abs(z2*ddy2))==0){
            if(val!=0) return printf("No\n"),void();
        }*/
        //else if(abs(val)%gcd(abs(z1*ddy),abs(z2*ddy2))!=0) return printf("No\n"),void();
        
    }
    
    ll d1=x3-x,d2=x2-x,dq=y3-y,dq2=y2-y;
    // qwqawaaqdjqwoidjqowdjoqwidjoqiwechowquebvowehfohwqefoihnwqrofih eofi hoeqaihgfoiwqe
    ll n1=u-x,n2=v-y;
    u-=n1,v-=n2;
    u2-=n1,v2-=n2;
    u3-=n1,v3-=n2;
    //
    pr ddq={x-x2,y-y2},ddp={x-x3,y-y3};
    vector<pair<tuple<ll,ll,ll>,tuple<ll,ll,ll>>> fin;
    ll a1=x+(x-x2),b1=y+(y-y2),a2=x+(x-x3),b2=y+(y-y3);
    fin.pb({{a2,b2,2},{a1,b1,3}});;
    a1=x+(x-x3),b1=y+(y-y3),a2=x+(x2-x3),b2=y+(y2-y3);
    fin.pb({{a1,b1,2},{a2,b2,3}});
    a1=x2,b1=y2,a2=x+(x2-x3),b2=y+(y2-y3);
    fin.pb({{a1,b1,2},{a2,b2,3}});
    a2=x3,b2=y3;
    fin.pb({{a1,b1,2},{a2,b2,3}});
    a1=x-(x2-x3),b1=y-(y2-y3);
    fin.pb({{a1,b1,2},{a2,b2,3}});
    a2=x+(x-x2),b2=y+(y-y2);
    fin.pb({{a1,b1,2},{a2,b2,3}});
    for(auto [p1,p2]:fin){
        auto [x,y,id]=p1;
        auto [x2,y2,id2]=p2;
        //printf("qwq\n");
        //printf("%lld %lld %lld %lld\n",x,y,x2,y2);
        if(u2==x&&v2==y&&u3==x2&&v3==y2) return printf("Yes\n"),void();
    }
    printf("No\n");
}
int main(){
    ll T=read();
    while(T--) solve();
    return 0;
}

