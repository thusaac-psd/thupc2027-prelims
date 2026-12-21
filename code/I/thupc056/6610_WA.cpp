#include<bits/stdc++.h>
#define ll long long
#define rep(i,a,b) for(int i=(a);i<=(int)(b);i++)
#define per(i,a,b) for(int i=(a);i>=(int)(b);i--)
#define all(v) v.begin(),v.end()
#define pb emplace_back
#define mkp make_pair
#define fi first
#define se second
using namespace std;
using pii=pair<int,int>;
using db=double;

struct node
{
    ll x,y;
    node operator +(const node &t) const {return (node){x+t.x,y+t.y};}
    node operator -(const node &t) const {return (node){x-t.x,y-t.y};}
    bool operator ==(const node &t) const {return x==t.x&&y==t.y;}
    bool operator !=(const node &t) const {return !((*this)==t);}
    node operator *(const ll t) const {return (node){x*t,y*t};}
};
ll getd(node a,node b)
{
    return (a.x-b.x)*(a.x-b.x)+(a.y-b.y)*(a.y-b.y);
}
void solve()
{
    node a,b,c,ta,tb,tc;
    cin>>a.x>>a.y>>b.x>>b.y>>c.x>>c.y>>ta.x>>ta.y>>tb.x>>tb.y>>tc.x>>tc.y;
    rep(i,0,2)
    {
        node na,nb,nc;
        if(i==0) na=ta,nb=tb,nc=tc;
        else if(i==1) na=tb,nb=tc,nc=ta;
        else na=tc,nb=ta,nc=tb;
        node py=na-a;
        node p1=c-b,p2=a-b;
        if(b+py==nb&&c+py==nc)
        {
            ll u2=(py.x*p1.y-py.y*p1.x)/(p2.x*p1.y-p2.y*p1.x),u1=0;
            if(p1.x) u1=(py.x-u2*p2.x)/p1.x;
            else u1=(py.y-u2*p2.y)/p1.y;
            if(p1*u1+p2*u2!=py) continue;
            u1=(u1%3+3)%3,u2=(u2%3+3)%3;
            if((u1+3-u2)%3==i) return cout<<"Yes\n",void();
        }
    }
    ta=tb+tc-ta;
    rep(i,0,2)
    {
        node na,nb,nc;
        if(i==0) na=ta,nb=tb,nc=tc;
        else if(i==1) na=tb,nb=tc,nc=ta;
        else na=tc,nb=ta,nc=tb;
        node py=na-a;
        node p1=c-b,p2=a-b;
        if(b+py==nb&&c+py==nc)
        {
            double t2=(py.x*p1.y-py.y*p1.x)/(p2.x*p1.y-p2.y*p1.x),t1=0;
            if(p1.x) t1=(py.x-t2*p2.x)/p1.x;
            else t1=(py.y-t2*p2.y)/p1.y;
            ll u1=t1,u2=t2;
            if(p1*u1+p2*u2!=py) continue;
            u1=(u1%3+3)%3,u2=(u2%3+3)%3;
            if((u1+3-u2)%3==i) return cout<<"Yes\n",void();
        }
    }
    cout<<"No\n";
}
int main()
{
    ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
    int T; cin>>T;
    while(T--) solve();
    return 0;
}