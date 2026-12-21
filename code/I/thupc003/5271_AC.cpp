#include<iostream>
#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
#include<vector>
#include<map>
#include<set>
#include<queue>
using namespace std;
typedef long long ll;
typedef long double ld;
struct point
{
    ll x,y;
    point operator - (const point &A) {
        return point{x-A.x,y-A.y};
    }
}p[3],q[3];
ll cross(point x,point y){return x.x*y.y-x.y*y.x;}
ll dir[3][2]={{-1,0},{1,-1},{0,1}};
int main()
{
    int T;scanf("%d",&T);
    while(T--)
    {
        for(int i=0;i<3;i++) scanf("%lld%lld",&p[i].x,&p[i].y);
        for(int i=0;i<3;i++) scanf("%lld%lld",&q[i].x,&q[i].y);
        ll k=cross(p[1]-p[0],p[2]-p[0]);
        bool check=1;
        for(int i=0;i<3;i++)
        {
            ll k1=cross(q[i]-p[0],p[1]-p[0]),k2=cross(q[i]-p[0],p[2]-p[0]);
            if(k1%k!=0||k2%k!=0) check=0;
            ll x=k2/k,y=-k1/k;q[i]={x,y};
            if(((x-y)%3+3)%3!=i) check=0;
        }
        for(int i=0;i<3;i++)
        {
            point P=q[i]-q[(i+1)%3];
            bool qwq=0;
            for(int j=0;j<3;j++)
                if((P.x==dir[j][0]&&P.y==dir[j][1])||(P.x==-dir[j][0]&&P.y==-dir[j][1])) qwq=1;
            check&=qwq;
        }
        if(check) printf("Yes\n");
        else printf("No\n");
    }
    return 0;
}