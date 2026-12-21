#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define mp make_pair
#define pii pair<int,int>
using namespace std;
const int inf=1e18;
int t,flg;
pii p[3],q[3];
bool operator==(const pii &x,const pii &y)
{
    return x.fi==y.fi&&x.se==y.se;
}
bool operator!=(const pii &x,const pii &y)
{
    return x.fi!=y.fi||x.se!=y.se;
}
pii operator+(const pii &x,const pii &y)
{
    return mp(x.fi+y.fi,x.se+y.se);
}
pii operator-(const pii &x,const pii &y)
{
    return mp(x.fi-y.fi,x.se-y.se);
}
int __div(int x,int y)
{
    if(x%y) flg=0;
    return x/y;
}
void solve()
{
    flg=1;
    for(int i=0;i<3;i++) scanf("%lld%lld",&p[i].fi,&p[i].se);
    for(int i=0;i<3;i++) scanf("%lld%lld",&q[i].fi,&q[i].se);
    int a=p[1].fi-p[0].fi,b=p[1].se-p[0].se;
    int c=p[2].fi-p[0].fi,d=p[2].se-p[0].se;
    // 以 (a,b) (c,d) 为基地向量变换
    for(int i=0;i<3;i++)
    {
        q[i].fi-=p[0].fi,q[i].se-=p[0].se;
        int x=__div(q[i].fi*d-q[i].se*b,a*d-b*c);
        int y=__div(q[i].se*a-q[i].fi*c,a*d-b*c);
        q[i].fi=x,q[i].se=y;
        // cerr<<i<<':'<<x<<' '<<y<<endl;
    }
    if(!flg) return printf("No\n"),void();
    // p[0] -> q[0] 走 (1,1) 和 (3,0)
    if(((q[0].fi-q[0].se)-(p[0].fi-p[0].se))%3) return printf("No\n"),void();
    q[1]=q[1]-q[0],q[2]=q[2]-q[0];
    if(q[1]!=mp(1,0)&&q[1]!=mp(-1,1)&&q[1]!=mp(0,-1)) return printf("No\n"),void();
    if(q[2]!=mp(0,1)&&q[2]!=mp(-1,0)&&q[2]!=mp(1,-1)) return printf("No\n"),void();
    if(q[1]+q[2]==mp(0,0)) return printf("No\n"),void();
    printf("Yes\n");
}
signed main()
{
    freopen("data.in","r",stdin);
    freopen("data.out","w",stdout);
    for(scanf("%lld",&t);t--;) solve();
    return 0;
}