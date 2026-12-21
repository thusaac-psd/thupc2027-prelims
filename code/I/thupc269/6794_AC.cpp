#include<bits/stdc++.h>
using namespace std;
// #define fileio
#define IOS
void ___()
{
#ifdef fileio
    freopen(".in","r",stdin);
    freopen(".out","w",stdout);
#endif
#ifdef IOS
    ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
    #define endl '\n'
#endif
}
#define ll long long
#define fi first
#define se second
typedef pair<ll,ll> pii;
const int _mxn=1e5+5;
pii p[6],q[6];
ll distsqr(pii a,pii b){return (a.fi-b.fi)*(a.fi-b.fi)+(a.se-b.se)*(a.se-b.se);}
ll cross(pii a,pii b){return a.fi*b.se-a.se*b.fi;}
pii operator-(pii a,pii b){return make_pair(a.fi-b.fi,a.se-b.se);}
pii operator-(pii b){return make_pair(0-b.fi,0-b.se);}
int main()
{
    ___();
    int _;
    cin>>_;
    while(_--)
    {
        for(int i=1;i<=3;i++)
            cin>>p[i].fi>>p[i].se;
        for(int i=1;i<=3;i++)
            cin>>q[i].fi>>q[i].se;
        pii p1=p[2]-p[1],p2=p[3]-p[1];
        pii q1=q[2]-q[1],q2=q[3]-q[1];
        bool ok=false;
        pair<pii,pii> t[]={
            {p1,p2},{p2-p1,p2},{p1,p1-p2},{p2-p1,-p1},{-p2,p1-p2},{-p2,-p1}
        };
        for(int i=0;i<6;i++)
            if(t[i]==make_pair(q1,q2))
            {
                ok=true;
                break;
            }
        if(!ok)
        {
            cout<<"No"<<endl;
            continue;
        }
        pii w=q[1]-p[1];
        ll d=cross(p1,p2),x=cross(w,p2),y=cross(p1,w);
        if(x%d||y%d)
        {
            cout<<"No"<<endl;
            continue;
        }
        x/=d,y/=d;
        cout<<((x-y)%3==0?"Yes":"No")<<endl;
    }
    return 0;
}