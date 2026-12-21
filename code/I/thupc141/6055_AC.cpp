#include<iostream>
#include<cstdio>
#define ll long long
using namespace std;
int t;
ll x1,y1,x2,y2,x3,y3;
ll u1,v1,u2,v2,u3,v3;
ll dx1,dy1,dx2,dy2;
void get_vec()
{
    dx1=x2+x3-(x1<<1);
    dy1=y2+y3-(y1<<1);
    dx2=x1+x2-(x3<<1);
    dy2=y1+y2-(y3<<1);
}
bool check(ll px,ll py,ll qx,ll qy)
{
    ll dx=qx-px;
    ll dy=qy-py;
    ll detA=dx1*dy2-dx2*dy1;
    ll detA1=dx*dy2-dx2*dy;
    ll detA2=dx1*dy-dx*dy1;
    if(detA!=0)
    {
        bool k1=detA1%detA;
        bool k2=detA2%detA;
        return (!k1)&&(!k2);
    }
    return (!detA1)&&(!detA2);
}
bool cb(ll qx,ll qy,ll bx,ll by)
{
    bool f=((qx==bx)&&(qy==by))||((qx==(-bx))&&(qy==(-by)));
    return f;
}
bool check2()
{
    ll bx1=x1-x2,by1=y1-y2;
    ll bx2=x1-x3,by2=y1-y3;
    ll bx3=x2-x3,by3=y2-y3;
    ll qx1=u1-u2,qy1=v1-v2;
    ll qx2=u1-u3,qy2=v1-v3;
    bool f1=cb(qx1,qy1,bx1,by1)&&(cb(qx2,qy2,bx2,by2)||cb(qx2,qy2,bx3,by3));
    bool f2=cb(qx1,qy1,bx2,by2)&&(cb(qx2,qy2,bx1,by1)||cb(qx2,qy2,bx3,by3));//((qx1==bx2)&&(qy1==by2))||((qx1==(-bx2))&&(qy1==(-by2)));
    bool f3=cb(qx1,qy1,bx3,by3)&&(cb(qx2,qy2,bx2,by2)||cb(qx2,qy2,bx1,by1));//((qx1==bx3)&&(qy1==by3))||((qx1==(-bx3))&&(qy1==(-by3)));
    return (f1||f2||f3);
}
int main()
{
    scanf("%d",&t);
    while(t--)
    {
        scanf("%lld%lld%lld%lld%lld%lld",&x1,&y1,&x2,&y2,&x3,&y3);
        scanf("%lld%lld%lld%lld%lld%lld",&u1,&v1,&u2,&v2,&u3,&v3);
        get_vec();
        if(check(x1,y1,u1,v1)&&check(x2,y2,u2,v2)&&check(x3,y3,u3,v3)&&check2()) printf("Yes\n");
        else printf("No\n");
    }
    return 0;
}