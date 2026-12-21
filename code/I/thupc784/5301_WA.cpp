//队内板子使用的模板代码来自 北京大学-摆烂人 下载链接找不到了。可能会有板子内容相同的情况。
#include<bits/stdc++.h>
#define int long long
using namespace std;
int px[3],py[3],qx[3],qy[3];
pair<pair<int,int>,int> p[3],q[3];
bool sol()
{
    for(int i=0;i<3;i++)
    {
        p[i]={{px[i],py[i]},i};
        q[i]={{qx[i],qy[i]},i};
    }
    sort(p,p+3);
    sort(q,q+3);
    int sx = q[0].first.first-p[0].first.first;
    int sy = q[0].first.second-p[0].first.second;
    // cerr<<sx<<' '<<sy<<'\n';
    for(int i=0;i<3;i++)
    {
        if(sx!=q[i].first.first-p[i].first.first)   return 0;
        if(sy!=q[i].first.second-p[i].first.second)   return 0;
    }
    int dx1 = p[1].first.first-p[0].first.first;
    int dy1 = p[1].first.second-p[0].first.second;
    int dx2 = p[2].first.first-p[0].first.first;
    int dy2 = p[2].first.second-p[0].first.second;
    // cerr<<dx1<<' '<<dy1<<'\n';
    // cerr<<dx2<<' '<<dy2<<'\n';
    //a x1 + b x2 = sx; 
    //a y1 + b y2 = sy;
    if((sx*dy1-sy*dx1)%(dx2*dy1-dy2*dx1)!=0)  return 0;
    int b = (sx*dy1-sy*dx1)/(dx2*dy1-dy2*dx1);
    if((sx*dy2-sy*dx2)%(dx1*dy2-dy1*dx2)!=0)  return 0;
    int a = (sx*dy2-sy*dx2)/(dx1*dy2-dy1*dx2);
    int t = ((a-b)%3+3)%3;
    // cerr<<a<<' '<<b<<' '<<t<<'\n';
    for(int i=0;i<3;i++)
    {
        if(((p[i].second-t)%3+3)%3!=q[i].second)  return 0;
    }
    return 1;
}
int T;
signed main()
{
    cin>>T;
    while(T--)
    {
        for(int i=0;i<3;i++)
            cin>>px[i]>>py[i];
        for(int i=0;i<3;i++)
            cin>>qx[i]>>qy[i];
        if(sol())
        {
            cout<<"Yes\n";
            continue;
        }
        px[0] = px[1]+px[2]-px[0];
        py[0] = py[1]+py[2]-py[0];
        if(sol())
        {
            cout<<"Yes\n";
            continue;
        }
        else
        {
            cout<<"No\n";
            continue;
        }
    }
}