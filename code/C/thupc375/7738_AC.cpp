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
inline ll read()
{
    ll x=0;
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
cint N=1e5;
cll inf=2e18;
int n,q;
ll c[N+1],t[N+1];
struct Deletable_Heap2{
    priority_queue<ll,vector<ll>,greater<ll>>p,q;
    void insert(cll x)
    {
        q.push(x);
    }
    void erase(cll x)
    {
        p.push(x);
    }
    void D()
    {
        while(!p.empty()&&p.top()==q.top())
        {
            p.pop();
            q.pop();
        }
    }
    ll top()
    {
        D();
        return (q.empty()?inf<<1:q.top());
    }
    bool empty()
    {
        D();
        return q.empty();
    }
}S[N+1];
#define pair pair<ll,int>
#define x first
#define y second
struct Deletable_Heap3{
    priority_queue<pair>p,q;
    void insert(const pair x)
    {
        q.push(x);
    }
    void erase(const pair x)
    {
        p.push(x);
    }
    void D()
    {
        while(!p.empty()&&p.top()==q.top())
        {
            p.pop();
            q.pop();
        }
    }
    pair top()
    {
        D();
        if(q.empty())return pair(0,0);
        return q.top();
    }
    bool empty()
    {
        D();
        return q.empty();
    }
}D;
struct Segment_Tree1{
    struct node{
        int l,r;
        int tag,mn;
    }t[(N+1)<<2|1];
    inline void adp(cint p,cint x)
    {
        t[p].tag+=x;
        t[p].mn+=x;
    }
    inline void push_up(cint p)
    {
        t[p].mn=min(t[p<<1].mn,t[p<<1|1].mn);
    }
    inline void push_down(cint p)
    {
        if(t[p].tag)
        {
            adp(p<<1,t[p].tag);
            adp(p<<1|1,t[p].tag);
            t[p].tag=0;
        }
    }
    void Build(cint p,cint l,cint r)
    {
        t[p].l=l;
        t[p].r=r;
        if(l==r)
        {
            t[p].mn=l;
            return;
        }
        cint mid=l+r>>1;
        Build(p<<1,l,mid);
        Build(p<<1|1,mid+1,r);
        push_up(p);
    }
    void build()
    {
        Build(1,0,n);
    }
    void Add(cint p,cint l,cint r,cint x)
    {
        if(t[p].l>r||t[p].r<l)return;
        if(t[p].l>=l&&t[p].r<=r)
        {
            adp(p,x);
            return;
        }
        push_down(p);
        Add(p<<1,l,r,x);
        Add(p<<1|1,l,r,x);
        push_up(p);
    }
    void add(cint l,cint r,cint x)
    {
        Add(1,l,r,x);
    }
    int ask()
    {
        return t[1].mn;
    }
    int Find(cint p)
    {
        if(t[p].l==t[p].r)return t[p].l;
        push_down(p);
        if(t[p<<1].mn<0)return Find(p<<1);
        return Find(p<<1|1);
    }
    int find()
    {
        return Find(1);
    }
}T1;
struct Segment_Tree2{
    struct node{
        int l,r;
        int mn;
    }t[(N+1)<<2|1];
    inline int cmin(cint p,cint q)
    {
        return (S[p].top()<=S[q].top()?p:q);
    }
    inline void push_up(cint p)
    {
        t[p].mn=cmin(t[p<<1].mn,t[p<<1|1].mn);
    }
    void Build(cint p,cint l,cint r)
    {
        t[p].l=l;
        t[p].r=r;
        if(l==r)
        {
            t[p].mn=l;
            return;
        }
        cint mid=l+r>>1;
        Build(p<<1,l,mid);
        Build(p<<1|1,mid+1,r);
        push_up(p);
    }
    void build()
    {
        Build(1,0,n);
    }
    void Update(cint p,cint x)
    {
        if(t[p].l>x||t[p].r<x||t[p].l==t[p].r)return;
        Update(p<<1,x);
        Update(p<<1|1,x);
        push_up(p);
    }
    void update(cint x)
    {
        Update(1,x);
    }
    int Ask(cint p,cint l,cint r)
    {
        if(t[p].l>r||t[p].r<l)return 0;
        if(t[p].l>=l&&t[p].r<=r)return t[p].mn;
        return cmin(Ask(p<<1,l,r),Ask(p<<1|1,l,r));
    }
    int ask(cint l,cint r)
    {
        return Ask(1,l,r);
    }
}T2;
map<pair,int>cnt;
bool insert(cll val,cint p)
{
    S[p].insert(val);
    T2.update(p);
    T1.add(p,n,-1);
    if(T1.ask()>-1)return 1;
    cint c=T2.ask(0,T1.find());
    cll w=S[c].top();
    S[c].erase(w);
    T2.update(c);
    T1.add(c,n,1);
    D.insert(pair(w,c));
    ++cnt[pair(w,c)];
    if(c==p&&w==val)return 0;
    return 1;
}
void erase(cll val,cint p)
{
    if(cnt[pair(val,p)])
    {
        D.erase(pair(val,p));
        --cnt[pair(val,p)];
    }
    else
    {
        S[p].erase(val);
        T2.update(p);
        T1.add(p,n,1);   
    }
    while(!D.empty())
    {
        pair pr=D.top();
        D.erase(pr);
        --cnt[pr];
        if(!insert(pr.x,pr.y))return;
    }
}
int main()
{
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    n=read();
    q=read();
    T1.build();
    T2.build();
    for(int i=1;i<=n;++i)
    {
        c[i]=max(0ll,n-read());
        t[i]=read();
        if(t[i]==-1)t[i]=inf;
        insert(t[i],c[i]);
    }
    princh((D.top().x==inf?-1:D.top().x),'\n');
    while(q--)
    {
        cint id=read();
        ll p=max(0ll,n-read()),val=read();
        if(val==-1)val=inf;
        erase(t[id],c[id]);
        c[id]=p;
        t[id]=val;
        insert(t[id],c[id]);
        princh((D.top().x==inf?-1:D.top().x),'\n');
    }
    return 0;
}