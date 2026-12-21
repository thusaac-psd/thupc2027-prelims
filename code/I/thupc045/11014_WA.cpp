#include<bits/stdc++.h>
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,l,r) for(int i=(l);i>=(r);i--)
#ifdef __unix__
#define gc getchar_unlocked
#else
#define gc _getchar_nolock
#endif
using namespace std;
typedef __int128 ll;
typedef long double ld;
const ld eps=1e-12;
inline ll rd(){
    ll res=0,p=1;
    char c=gc();
    while(c<'0'||c>'9'){
        if(c=='-')p=-1;
        c=gc();
    }
    while(c>='0'&&c<='9')res=(res<<3)+(res<<1)+(c^'0'),c=gc();
    return res*p;
}
bool ok;
ll px[5],py[5],tx[5],ty[5],qx[5],qy[5];
inline ll dis(ll x1,ll y1,ll x2,ll y2){
    return (x1-x2)*(x1-x2)+(y1-y2)*(y1-y2);
}
inline ll gcd(ll a,ll b){
    return b?gcd(b,a%b):a;
}
typedef pair<ll,ll> pr;
inline void exgcd(ll a,ll b,ll &x,ll &y){
    if(!b){
        x=1,y=0;
        return;
    }
    exgcd(b,a%b,x,y);
    ll t=x;
    x=y;
    y=t-a/b*y;
}
inline pair<pr,pr> getp(ll a,ll b,ll c){
    if(!a){
        if(c%b)ok=false;
        return {{0,c/b},{1,0}};
    }
    if(!b){
        if(c%a)ok=false;
        return {{c/a,0},{0,1}};
    }
    ll g=gcd(a,b);
    if(c%g){
        ok=false;
        return {{0,0},{0,0}};
    }
    a/=g,b/=g,c/=g;
    ll x,y;
    exgcd(abs((long long)a),abs((long long)b),x,y);
    x*=a/abs((long long)a),y*=b/abs((long long)b);
    return make_pair(make_pair(x*c,y*c),make_pair(b,-a));
}
inline bool check(ll x,pair<pr,pr> &pa,pair<pr,pr> &pb){
    if((x-pa.first.first)%pa.second.first||(x-pb.first.first)%pb.second.first)return false;
    ll v1=pa.first.second+(x-pa.first.first)/pa.second.first*pa.second.second;
    ll v2=pb.first.second+(x-pb.first.first)/pb.second.first*pb.second.second;
    return v1==v2;
}
inline bool check(){
    // rep(i,1,3)rep(j,i+1,3){
    //     if(dis(px[i],py[i],px[j],py[j])!=dis(qx[i],qy[i],qx[j],qy[j]))return false;
    // }
    ok=true;
    if(px[1]!=qx[1]||py[1]!=qy[1]){

        pair<pr,pr> pa=getp(-2*(px[2]-px[1])+px[3]-px[1],2*(px[3]-px[1])-px[2]+px[1],qx[1]-px[1]);
        pair<pr,pr> pb=getp(-2*(py[2]-py[1])+py[3]-py[1],2*(py[3]-py[1])-py[2]+py[1],qy[1]-py[1]);
        if(!ok)return false;
        if(!pa.second.first&&!pb.second.first){
            if(pa.first.first!=pb.first.first)return false;
        }
        else if(!pa.second.first){
            pa.second.first=1;
            if(!check(pa.first.first,pa,pb))return false;
        }
        else if(!pb.second.first){
            pb.second.first=1;
            if(!check(pb.first.first,pa,pb))return false;
        }
        else if(pa.second.first*pb.second.second!=pb.second.first*pa.second.second){
            if(pa.second.second*pb.second.first>pb.second.second*pa.second.first)swap(pa,pb);
            ll l=-1e18,r=1e18,mid;
            r<<=5;
            l=-r;
            while(l<=r){
                mid=(l+r)>>1;
                ld v1=pa.first.second+ld(mid-pa.first.first)/pa.second.first*pa.second.second;
                ld v2=pb.first.second+ld(mid-pb.first.first)/pb.second.first*pb.second.second;
                if(v1-v2>eps)l=mid+1;
                else r=mid-1;
            }
            if(!check(l-2,pa,pb)&&!check(l-1,pa,pb)&&!check(l,pa,pb)&&!check(l+1,pa,pb)&&!check(l+2,pa,pb))return false;
        }
        else{
            ld v1=pa.first.second+ld(-pa.first.first)/pa.second.first*pa.second.second;
            ld v2=pb.first.second+ld(-pb.first.first)/pb.second.first*pb.second.second;
            if(fabs(v1-v2)>eps)return false;
            ll kon=gcd(abs((long long)pa.second.first),abs((long long)pb.second.first));
            if((pa.first.first-pb.first.first)%kon)return false;
        }
    }
    //kx+b=kx+b (k-k)x=b-b
    rep(i,1,3)tx[i]=px[i],ty[i]=py[i];
    rep(i,1,6){
        bool flag=true;
        rep(j,1,3)flag&=(tx[j]-tx[1]==qx[j]-qx[1]&&ty[j]-ty[1]==qy[j]-qy[1]);
        if(flag)return true;
        if(i&1){
            tx[2]=tx[1]+tx[3]-tx[2];
            ty[2]=ty[1]+ty[3]-ty[2];
        }
        else{
            tx[3]=tx[1]+tx[2]-tx[3];
            ty[3]=ty[1]+ty[2]-ty[3];
        }
    }
    rep(i,1,3)assert(px[i]==tx[i]&&py[i]==ty[i]);
    return false;
}
int main(){
    // cout<<(-10)%3<<endl;
    int it=rd();
    while(it--){
        rep(i,1,3){
            px[i]=rd(),py[i]=rd();
        }
        rep(i,1,3){
            qx[i]=rd();
            qy[i]=rd();
        }
        printf(check()?"Yes\n":"No\n");
    }
    return 0;
}