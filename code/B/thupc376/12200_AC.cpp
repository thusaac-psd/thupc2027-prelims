#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#define ll long long
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
using namespace std;
const int N = 1.5e5+5,M = 1.5e7+5;
int len[N],son[N][26],n,tot,cnt,sum,lim;
int pre[M],suf[M],pos[N],q[N*3],num[N*3],m;
vector<int> g[N*3];
bool vis[N*3],rev;
char *s[N],tmp[M];
struct node{bool vis;int tag,c,id,d,fail;}t[M];
int get(int r,int c)
{
    while(1)
    {
        if(t[r].c == c)return t[r].id;
        if(t[r].c == -2&&son[t[r].id][c])return son[t[r].id][c];
        if(r == 1)return 1;
        r = t[r].fail;
    }
}
int ins(int u,int c,int d)
{
    int v;
    if(!~t[u].c)t[u].c = c,t[u].id = v = ++tot;
    else if(t[u].c == -2)
    {
        int &nex = son[t[u].id][c];
        if(!nex)nex = ++tot;
        v = nex;
    }
    else if(c == t[u].c)v = t[u].id;
    else
    {
        son[++cnt][t[u].c] = t[u].id;
        son[cnt][c] = v = ++tot;
        t[u].c = -2;t[u].id = cnt;
    }
    if(!t[v].d)t[v].c = -1,t[v].d = d,t[v].fail = u==1?1:get(t[u].fail,c);
    return v;
}
void build()
{
    t[cnt = tot = 1] = {0,0,-2,1,0,1};
    lim = M;
    for(int i = 1;i <= n;i++)pos[i] = 1,q[i] = i,lim = min(lim,len[i]);
    for(int d = 1,m = n;m;d++)
    {
        int k = 0;
        for(int j = 1;j <= m;j++)
        {
            int i = q[j];
            pos[i] = ins(pos[i],s[i][d]-'a',d);
            if(d == len[i])t[pos[i]].tag++;
            else q[++k] = i;
        }
        m = k;
    }
}
void up(int u)
{
    int r = 0;q[++r] = u;vis[u] = 1;
    while(r)
    {
        u = q[r--];cnt += num[u];
        for(int v : g[u])if(!vis[v])vis[v] = 1,q[++r] = v;
    }
}
inline void put(int x,int y)
{
    if(rev)swap(x,y);
    if(x == y||vis[y])return ;
    if(vis[x])up(y);
    else g[x].push_back(y);
}
inline void merge(int &x,int y,bool p)
{
    if(!x){x = y;return ;}
    int z = ++m;
    if(p)put(z,x),put(z,y);
    else put(x,z),put(y,z);
    x = z;
}
int solve(int k)
{
    if(!k)return 0;
    cnt = m = 0;
    for(int i = 1;i <= n;i++)
    {
        int u = pos[i];
        if(!pre[u])pre[u] = suf[u] = ++m,num[m] = t[u].tag;
    }
    up(1);
    if(cnt == n)return k;
    for(int u = tot;u > 1;u--)
    {
        if(t[u].c >= 0)merge(pre[u],pre[t[u].id],1);
        else if(t[u].c == -2)
            for(int i = 0,v;i < 26;i++)
                if((v = son[t[u].id][i]))merge(pre[u],pre[v],1);
        if(!suf[u])continue;
        put(suf[u],pre[u]);
        if(cnt == n)return min(k,t[u].d);
        if(t[u].fail != 1)merge(suf[t[u].fail],suf[u],0);
    }
    return 0;
}
void op()
{
    rev = 1;
    for(int i = 1;i <= m;i++)vis[i] = 0,g[i].clear();
    memset(pre,0,sizeof(int)*(tot+1));
    memset(suf,0,sizeof(int)*(tot+1));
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
inline void rds(char *s,int &n)
{
    char c;while((c = getchar()) <= ' ');
    s[n = 1] = c;
    while((c = getchar()) > ' ')s[++n] = c;
}
int main()
{
    // freopen(".in","r",stdin);
    // freopen(".out","w",stdout);
    n = rd();
    for(int i = 1;i <= n;i++)
        s[i] = tmp+sum,rds(s[i],len[i]),sum += len[i];
    build();int res = solve(lim);
    op();res = solve(res);
    cout << res << endl;
    return 0;
}