#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#define ll long long
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
using namespace std;
const int N = 10,op[6][2] = {0,0,1,0,2,0,3,0,1,2,2,1};

struct node
{
    ll x,y;
    friend node operator + (const node &x,const node &y){return {x.x+y.x,x.y+y.y};}
    friend node operator - (const node &x,const node &y){return {x.x-y.x,x.y-y.y};}
    friend node operator * (const node &x,ll y){return {x.x*y,x.y*y};}
    friend __int128 operator * (const node &x,const node &y){return (__int128)x.x*y.y-(__int128)x.y*y.x;}
    friend bool operator == (const node &x,const node &y){return x.x==y.x&&x.y==y.y;}
}p[N],q[N],a[N];

bool check()
{
    node u = p[2]+p[3]-p[1]*2,v = p[1]+p[3]-p[2]*2;
    __int128 val = u*v;
    for(int i = 0;i < 6;i++)
    {
        for(int j : {1,2,3})a[j] = p[j];
        for(int j : {0,1})
        {
            int x = op[i][j];
            if(x)a[x] = a[x%3+1]+a[(x+1)%3+1]-a[x];
        }
        node t = q[1]-a[1];
        if(q[2]-a[2] == t&&q[3]-a[3] == t)
            if(t*v%val==0&&t*u%val==0)return 1;
    }
    return 0;
}
char buf[1<<21],*p1,*p2;
inline int rd()
{
    char c;int f = 1;
    while(!isdigit(c = getchar()))if(c=='-')f = -1;
    int x = c-'0';
    while(isdigit(c = getchar()))x = x*10+(c^48);
    return x*f;
}
int main()
{
    // freopen(".in","r",stdin);
    // freopen(".out","w",stdout);
    for(int t = rd();t--;)
    {
        for(int i : {1,2,3})p[i] = {rd(),rd()};
        for(int i : {1,2,3})q[i] = {rd(),rd()};
        puts(check()?"Yes":"No");
    }
    return 0;
}