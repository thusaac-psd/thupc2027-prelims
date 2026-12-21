#include <bits/stdc++.h>
using namespace std;
#define int long long

struct Node{int xa,ya,xb,yb,xc,yc;}s,t;

void solve(){
    cin>>s.xa>>s.ya>>s.xb>>s.yb>>s.xc>>s.yc;
    cin>>t.xa>>t.ya>>t.xb>>t.yb>>t.xc>>t.yc;
    int sx=s.xa+s.xb+s.xc,sy=s.ya+s.yb+s.yc,tx=t.xa+t.xb+t.xc,ty=t.ya+t.yb+t.yc;
    int mod3=0;
    if(abs(sx-tx)%3==0&&abs(sy-ty)%3==0)mod3=1;
    if(abs(sx+tx)%3==0&&abs(sy+ty)%3==0)mod3=2;
    int rp=(s.xb-s.xa)*(s.yc-s.ya)-(s.xc-s.xa)*(s.yb-s.ya);
    int rq=(t.xb-t.xa)*(t.yc-t.ya)-(t.xc-t.xa)*(t.yb-t.ya);
    bool flag=(mod3==1&&rp*rq>=0)||(mod3==2&&rp*rq<=0);
    int s1=(s.xa&1)*2+(s.ya&1),s2=(s.xb&1)*2+(s.yb&1),s3=(s.xc&1)*2+(s.yc&1);
    int t1=(t.xa&1)*2+(t.ya&1),t2=(t.xb&1)*2+(t.yb&1),t3=(t.xc&1)*2+(t.yc&1);
    int v1=s1^s2^s3;
    int ns1=s1^v1, ns2=s2^v1, ns3=s3^v1;
    int sum1=s1+s2+s3, cnt1=s1*s1+s2*s2+s3*s3;
    int sum2=t1+t2+t3, cnt2=t1*t1+t2*t2+t3*t3;
    int sum3=ns1+ns2+ns3, cnt3=ns1*ns1+ns2*ns2+ns3*ns3;
    bool flag2=0;
    if((sum1==sum2&&cnt1==cnt2)||(sum3==sum2&&cnt3==cnt2))flag2=1;
    if(flag&&flag2)cout<<"Yes\n";
    else cout<<"No\n";
}

signed main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T;
    cin>>T;
    while(T--)solve();
    return 0;
}