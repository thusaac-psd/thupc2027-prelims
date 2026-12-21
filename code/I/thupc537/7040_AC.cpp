#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using lll=__int128;
bool check(lll t1,lll t2,lll t3,lll t4,lll t5,lll t6)
{
    // cerr<<t1<<' '<<t2<<' '<<t3<<' '<<t4<<' '<<t5<<' '<<t6<<'\n';
    if(t1*t4-t2*t3==0)
    {
        if(t1*t6-t3*t5!=0) return false;
        if(!t1&&!t2) return t4==0;
        if(!t1) return t4%t2==0;
        if(!t2) return t4%t1==0;
        return t4%__gcd(t1,t2)==0;
    }
    lll d=t1*t4-t2*t3;
    return (t4*t5-t2*t6)%d==0&&(t1*t6-t3*t5)%d==0;
}
struct node
{
    ll x,y;
    bool operator ==(const node& t)const
    {
        return x==t.x&&y==t.y;
    }
}A,B,C,D,E,F;
void duichen(node &A,node B,node C)
{
    A.x=B.x+C.x-A.x;
    A.y=B.y+C.y-A.y;
    return;
}
void solve()
{
    scanf("%lld%lld%lld%lld%lld%lld",&A.x,&A.y,&B.x,&B.y,&C.x,&C.y);
    scanf("%lld%lld%lld%lld%lld%lld",&D.x,&D.y,&E.x,&E.y,&F.x,&F.y);
    ll t1=2*B.x-A.x-C.x;
    ll t2=B.x+C.x-2*A.x;
    ll t3=2*B.y-A.y-C.y;
    ll t4=B.y+C.y-2*A.y;
    if(!check(t1,t2,t3,t4,D.x-A.x,D.y-A.y)) return puts("No"),void();
    B.x+=D.x-A.x,C.x+=D.x-A.x,A.x=D.x;
    B.y+=D.y-A.y,C.y+=D.y-A.y,A.y=D.y;
    if(A==D&&B==E&&C==F) return puts("Yes"),void();
    duichen(B,A,C);
    if(A==D&&B==E&&C==F) return puts("Yes"),void();
    duichen(C,A,B);
    if(A==D&&B==E&&C==F) return puts("Yes"),void();
    duichen(B,A,C);
    if(A==D&&B==E&&C==F) return puts("Yes"),void();
    duichen(C,A,B);
    if(A==D&&B==E&&C==F) return puts("Yes"),void();
    duichen(B,A,C);
    if(A==D&&B==E&&C==F) return puts("Yes"),void();
    puts("No");
    return;
}
int main()
{
    int t;
    scanf("%d",&t);
    while(t--) solve();
    return 0;
}