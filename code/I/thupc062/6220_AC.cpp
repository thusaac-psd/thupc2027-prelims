#include<iostream>
#define int __int128_t
using namespace std;
struct point
{
    long long x,y;
    point(){}
    point(int x,int y):x(x),y(y){}
    point operator + (const point& b) const {return point(x+b.x,y+b.y);}
    point operator - (const point& b) const {return point(x-b.x,y-b.y);}
    point operator * (long long k) const {return point(x*k,y*k);}
    bool operator < (const point& b) const {return (x==b.x)?y<b.y:x<b.x;}
    bool operator == (const point& b) const {return x==b.x && y==b.y;}
};
point abs(point x){return (x.x>0 || (x.x==0 && x.y>=0))?x:x*-1;}
bool flag;
point split(point a,point i,point j)
{
    long long x,y;
    {
        long long up=(a.x*j.y-a.y*j.x);
        long long dn=(i.x*j.y-j.x*i.y);
        if(up%dn!=0)    return flag=1,a;
        x=up/dn;
    }
    {
        long long up=(a.y*i.x-a.x*i.y);
        long long dn=(i.x*j.y-j.x*i.y);
        if(up%dn!=0)    return flag=1,a;
        y=up/dn;
    }
    return point(x,y);
}
signed main()
{
    long long n; cin >> n;
    while(n--)
    {
        point a,b,c,x,y,z;
        cin>>a.x>>a.y>>b.x>>b.y>>c.x>>c.y>>x.x>>x.y>>y.x>>y.y>>z.x>>z.y;
        b=b-a;
        c=c-a;
        x=x-a;
        y=y-a;
        z=z-a;
        a=a-a;
        flag=0;
       if(b.x*c.y==c.x*b.y)
       {
           cout<<"No\n";
           continue;
       }
        point p=split(x,b,c),q=split(y,b,c),r=split(z,b,c);
        if(flag)    cout<<"No\n";
        else
        {
            int tx=0,ty=0;
            tx+=abs((p-q).x),ty+=abs((p-q).y);
            tx+=abs((q-r).x),ty+=abs((q-r).y);
            tx+=abs((r-p).x),ty+=abs((r-p).y);
            if(tx!=2 || ty!=2 || p==q || q==r || r==p)    cout<<"No\n";
            else
            {
                if(((p.x-p.y)%3+3)%3!=0 || ((q.x-q.y)%3+3)%3!=1 || ((r.x-r.y)%3+3)%3!=2)    cout<<"No\n";
                else    cout<<"Yes\n";
            }
        }
    }
}