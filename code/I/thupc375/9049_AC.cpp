#include<bits/stdc++.h>
#define cint const int
#define uint unsigned int
#define cuint const unsigned int
#define ll long long
#define cll const long long
#define ull unsigned long long
#define cull const unsigned long long
#define sh short
#define csh const short
#define ush unsigned short
#define cush const unsigned short
using namespace std;
namespace FastIO
{
    const int BUF_SIZE=1<<20;
    char in_buf[BUF_SIZE],out_buf[BUF_SIZE];
    char* in_ptr=in_buf+BUF_SIZE;
    char* out_ptr=out_buf;
    char get_char()
    {
        if(in_ptr==in_buf+BUF_SIZE)
        {
            in_ptr=in_buf;
            fread(in_buf,1,BUF_SIZE,stdin);
        }
        return *in_ptr++;
    }
    void put_char(char c)
    {
        if(out_ptr==out_buf+BUF_SIZE)
        {
            fwrite(out_buf,1,BUF_SIZE,stdout);
            out_ptr=out_buf;
        }
        *out_ptr++=c;
    }
    struct Flusher
    {
        ~Flusher()
        {
            if(out_ptr!=out_buf)
            {
                fwrite(out_buf,1,out_ptr-out_buf,stdout);
            }
        }
    } flusher;
}
#define getchar FastIO::get_char
#define putchar FastIO::put_char
inline int read()
{
    int x=0;
    bool zf=1;
    char ch=getchar();
    while(ch<'0'||ch>'9')
    {
        if(ch=='-')
        {
            zf=0;
        }
        ch=getchar();
    }
    while(ch>='0'&&ch<='9')
    {
        x=(x<<1)+(x<<3)+(ch^48);
        ch=getchar();
    }
    return zf?x:-x;
}
void print(cint x)
{
    if(x==0)
    {
        putchar('0');
        return;
    }
    char buf[12];
    int len=0,y=x;
    if(y<0)
    {
        putchar('-');
        y=-y;
    }
    while(y)
    {
        buf[len++]=(y%10)+'0';
        y/=10;
    }
    while(len--)
    {
        putchar(buf[len]);
    }
}
inline void princh(cint x,const char ch)
{
    print(x);
    putchar(ch);
}
struct point{
    ll x,y;
}p1,p2,p3,q1,q2,q3;
point readp()
{
    point p;
    p.x=read();
    p.y=read();
    return p;
}
point operator-(point p,point q)
{
    return point{p.x-q.x,p.y-q.y};
}
point operator-=(point &p,point q)
{
    return p=point{p.x-q.x,p.y-q.y};
}
bool get(point &q)
{
    ll a,b;
    if((q.x*p3.y-p3.x*q.y)%(p2.x*p3.y-p3.x*p2.y)!=0)return 0;
    a=(q.x*p3.y-p3.x*q.y)/(p2.x*p3.y-p3.x*p2.y);
    if((q.x*p2.y-p2.x*q.y)%(p3.x*p2.y-p2.x*p3.y)!=0)return 0;
    b=(q.x*p2.y-p2.x*q.y)/(p3.x*p2.y-p2.x*p3.y);
    q=point{a,b};
    return 1;
}
#define NO return puts("No"),void();
#define YES return puts("Yes"),void();
bool check()
{
    if(q2.x==q1.x&&q2.y==q1.y+1&&q3.y==q1.y&&q3.x==q1.x+1)return 1;
    if(q2.x==q1.x&&q2.y==q1.y-1&&q3.y==q1.y&&q3.x==q1.x-1)return 1;
    return 0;
}
bool CHECK()
{
    if(check())return 1;
    swap(q2,q3);
    if(check())return 1;
    swap(q2,q3);
    return 0;
}
void solve()
{
    p1=readp();
    p2=readp();
    p3=readp();
    q1=readp();
    q2=readp();
    q3=readp();
    p2-=p1;
    p3-=p1;
    q1-=p1;
    q2-=p1;
    q3-=p1;
    if(!get(q1))NO;
    if(!get(q2))NO;
    if(!get(q3))NO;
    if((q1.x-q1.y)%3!=0)NO;
    if(((q2.x-q2.y)%3+3)%3!=1)NO;
    if(((q3.x-q3.y)%3+3)%3!=2)NO;
    if(CHECK())YES;
    swap(q1,q2);
    if(CHECK())YES;
    swap(q1,q3);
    if(CHECK())YES;
    NO;
}
int main()
{
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    int T=read();
    while(T--)solve();
    return 0;
}