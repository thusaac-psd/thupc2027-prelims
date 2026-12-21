#include<bits/stdc++.h>
#define int long long
using namespace std;
void solve()
{
    int x1,y1,x2,y2,x3,y3;
    int u1,v1,u2,v2,u3,v3;
    cin>>x1>>y1>>x2>>y2>>x3>>y3;
    cin>>u1>>v1>>u2>>v2>>u3>>v3;
    pair<int,int> t1[3]=
    {
        {x2-x1,y2-y1},
        {x3-x2,y3-y2},
        {x1-x3,y1-y3}
    };
    pair<int,int> t2[3]=
    {
        {u2-u1,v2-v1},
        {u3-u2,v3-v2},
        {u1-u3,v1-v3}
    };
    sort(t1,t1+3);
    sort(t2,t2+3);
    if(t1[0]!=t2[0]||t1[1]!=t2[1]||t1[2]!=t2[2])
    {
        cout<<"No\n";
        return;
    }
    int dx1=x2-x1,dy1=y2-y1;
    int dx2=x3-x1,dy2=y3-y1;
    int wx=u1-x1,wy=v1-y1;
    int d=dx1*dy2-dy1*dx2;
    int da=wx*dy2-wy*dx2;
    int db=dx1*wy-dy1*wx;
    if(da%d!=0||db%d!=0)
    {
        cout<<"No\n";
        return;
    }
    int a=da/d;
    int b=db/d;
    if((a%3-b%3)%3==0)
    {
        cout<<"Yes\n";
    }
    else
    {
        cout<<"No\n";
    }
}
signed main()
{
    int T;
    cin>>T;
    while(T--)
    {
        solve();
    }
    return 0;
}