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
void print(cll x)
{
    if(x==0)
    {
        putchar('0');
        return;
    }
    char buf[20];
    int len=0;
    ll y=x;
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
inline void princh(cll x,const char ch)
{
    print(x);
    putchar(ch);
}
cint N=3e5+1,M=6e5,inf=1e9;
int n,m,s,t;
struct edge{
    int to,nxt,val;
}E[M<<1|1];
int head[N+1];
int tot;
bool flag[N+1];
int vis[M+1];
inline void add_edge(cint u,cint v,cint w)
{
    E[++tot]={v,head[u],w};
    head[u]=tot;
}
int eu[M+1],ev[M+1],ew[M+1];
void dfs(cint u)
{
    if(flag[u])return;
    flag[u]=1;
    for(int i=head[u];i;i=E[i].nxt)
    {
        ++vis[i];
        dfs(E[i].to);
    }
}
struct ed{
    int u,v,w;
};
vector<ed>ES;
int f[N+1];
int find(cint u){return (f[u]==u?u:f[u]=find(f[u]));}
int main()
{
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    n=read()+1;
    m=read();
    for(int i=1;i<=m;++i)
    {
        eu[i]=read();
        ev[i]=read();
        ew[i]=read();
    }
    s=read();
    t=n;
    int k=read();
    for(int i=1;i<=k;++i)
    {
        ++m;
        eu[m]=read();
        ev[m]=t;
        ew[m]=inf;
    }
    for(int i=1;i<=m;++i)add_edge(eu[i],ev[i],ew[i]);
    dfs(s);
    for(int i=1;i<=n;++i)
    {
        flag[i]=head[i]=0;
    }
    tot=0;
    for(int i=1;i<=m;++i)add_edge(ev[i],eu[i],ew[i]);
    dfs(t);
    for(int i=1;i<=m;++i)
    {
        if(vis[i]==2)ES.push_back({eu[i],ev[i],ew[i]});
    }
    ll s=0;
    for(ed e:ES)s+=e.w;
    sort(ES.begin(),ES.end(),[&](ed p,ed q){return p.w>q.w;});
    for(int i=1;i<=n;++i)f[i]=i;
    for(ed e:ES)
    {
        if(find(e.u)==find(e.v))continue;
        s-=e.w;
        f[find(e.u)]=find(e.v);
    }
    print(s);
    return 0;
}