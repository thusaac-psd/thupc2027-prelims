#include<bits/stdc++.h>
using namespace std;

namespace yyc{
    using ll=long long;
    ll gcd(const ll x,const ll y){return x==0?y:gcd(y%x,x);}
    __int128 ABS(const __int128 x){return x<0?-x:x;}
    inline bool check(ll x1,ll y1,ll x2,ll y2,ll x3,ll y3,ll u1,ll v1,ll u2,ll v2,ll u3,ll v3){
        x2-=x1,y2-=y1,x3-=x1,y3-=y1,u1-=x1,v1-=y1,u2-=x1,v2-=y1,u3-=x1,v3-=y1,x1=y1=0;
        if(u1+x2!=u2||v1+y2!=v2||u1+x3!=u3||v1+y3!=v3)return false;
        ll A1=x2*3,B1=2*x3-x2,C1=u1;
        ll A2=y2*3,B2=2*y3-y2,C2=v1;
        if(A1!=A2){
            if(A1==0){
                if(B1==0)return C1==0;
                if(abs(C1)%abs(B1)!=0)return false;
                return abs(C2-C1/B1*B2)%abs(A2)==0;
            }
            if(A2==0){
                if(B2==0)return C2==0;
                if(abs(C2)%abs(B2)!=0)return false;
                return abs(C1-C2/B2*B1)%abs(A1)==0;
            }
            ll g=gcd(A1,A2);
            ll t1=A2/g,t2=A1/g;
            A1*=t1,B1*=t1,C1*=t1;
            A2*=t2,B2*=t2,C2*=t2;
        }
        if(A1==A2){
            __int128 B=B1-B2,C=C1-C2;
            if(B==0)return C==0;
            if(ABS(C)%ABS(B)!=0)return false;
            if(A1==0)return C-C/B*B1==0&&C-C/B*B2==0;
            return ABS(C-C/B*B1)%ABS(A1)==0&&ABS(C-C/B*B2)%ABS(A2)==0;
        }
    }
    inline void main(){
        ll x1,y1,x2,y2,x3,y3;cin>>x1>>y1>>x2>>y2>>x3>>y3;
        ll u1,v1,u2,v2,u3,v3;cin>>u1>>v1>>u2>>v2>>u3>>v3;
        if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void(0);
        x1=x2+x3-x1,y1=y2+y3-y1;
        if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void(0);
        x2=x1+x3-x2,y2=y1+y3-y2;
        if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void(0);
        x3=x1+x2-x3,y3=y1+y2-y3;
        if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void(0);
        x1=x2+x3-x1,y1=y2+y3-y1;
        if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void(0);
        x2=x1+x3-x2,y2=y1+y3-y2;
        if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void(0);
        x3=x1+x2-x3,y3=y1+y2-y3;
        if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void(0);
        x1=x2+x3-x1,y1=y2+y3-y1;
        if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void(0);
        x2=x1+x3-x2,y2=y1+y3-y2;
        if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void(0);
        x3=x1+x2-x3,y3=y1+y2-y3;
        if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void(0);
        x1=x2+x3-x1,y1=y2+y3-y1;
        if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void(0);
        x2=x1+x3-x2,y2=y1+y3-y2;
        if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void(0);
        cout<<"No\n";
    }
}

signed main(){
    cin.tie(0),cout.tie(0),ios::sync_with_stdio(false);
    int t=1;cin>>t;while(t--)yyc::main();return 0;
}