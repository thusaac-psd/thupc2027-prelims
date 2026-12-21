#include<bits/stdc++.h>
#define int long long
using namespace std;
int t;
struct node
{
    int x,y;
    bool operator<(const node&o)const
    {
        return x==o.x?y<o.y:x<o.x;
    }
    bool operator!=(const node&o)const
    {
        return x!=o.x||y!=o.y;
    }
    node operator-(const node&o)const
    {
        return{x-o.x,y-o.y};
    }
}a[3],b[3],da[3],db[3];
bool chk()
{
    sort(da,da+3);
    sort(db,db+3);
    for(int i=0;i<3;i++)
        if(da[i]!=db[i])return 1;
    node u=da[1]-da[0],v=da[2]-da[0],w=b[0]-a[0];
    long long d=1ll*u.x*v.y-1ll*u.y*v.x,n=1ll*u.x*w.y-1ll*u.y*w.x,m=1ll*v.x*w.y-1ll*v.y*w.x;
    if(d)return n%d||m%d;
    if(m)return 1;
    if(v.x)return w.x%__gcd(u.x,v.x);
    if(v.y)return w.y%__gcd(u.y,v.y);
    return w.x||w.y;
}
signed main()
{
    cin>>t;
    while(t--)
    {
        for(int i=0;i<3;i++)
            cin>>a[i].x>>a[i].y;
        for(int i=0;i<3;i++)
            cin>>b[i].x>>b[i].y;
        for(int i=0;i<3;i++)
        {
            da[i]=a[i]-a[(i+2)%3];
            db[i]=b[i]-b[(i+2)%3];
        }
        cout<<(chk()?"No":"Yes")<<'\n';
    }
    return 0;
}