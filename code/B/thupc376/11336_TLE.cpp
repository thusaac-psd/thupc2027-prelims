#pragma GCC optimize(1)
#pragma GCC optimize(2)
#pragma GCC optimize(3)
#pragma GCC optimize("Ofast")
#pragma GCC optimize("inline")
#pragma GCC optimize("-fgcse")
#pragma GCC optimize("-fgcse-lm")
#pragma GCC optimize("-fipa-sra")
#pragma GCC optimize("-ftree-pre")
#pragma GCC optimize("-ftree-vrp")
#pragma GCC optimize("-fpeephole2")
#pragma GCC optimize("-ffast-math")
#pragma GCC optimize("-fsched-spec")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("-falign-jumps")
#pragma GCC optimize("-falign-loops")
#pragma GCC optimize("-falign-labels")
#pragma GCC optimize("-fdevirtualize")
#pragma GCC optimize("-fcaller-saves")
#pragma GCC optimize("-fcrossjumping")
#pragma GCC optimize("-fthread-jumps")
#pragma GCC optimize("-funroll-loops")
#pragma GCC optimize("-fwhole-program")
#pragma GCC optimize("-freorder-blocks")
#pragma GCC optimize("-fschedule-insns")
#pragma GCC optimize("inline-functions")
#pragma GCC optimize("-ftree-tail-merge")
#pragma GCC optimize("-fschedule-insns2")
#pragma GCC optimize("-fstrict-aliasing")
#pragma GCC optimize("-fstrict-overflow")
#pragma GCC optimize("-falign-functions")
#pragma GCC optimize("-fcse-skip-blocks")
#pragma GCC optimize("-fcse-follow-jumps")
#pragma GCC optimize("-fsched-interblock")
#pragma GCC optimize("-fpartial-inlining")
#pragma GCC optimize("no-stack-protector")
#pragma GCC optimize("-freorder-functions")
#pragma GCC optimize("-findirect-inlining")
#pragma GCC optimize("-frerun-cse-after-loop")
#pragma GCC optimize("inline-small-functions")
#pragma GCC optimize("-finline-small-functions")
#pragma GCC optimize("-ftree-switch-conversion")
#pragma GCC optimize("-foptimize-sibling-calls")
#pragma GCC optimize("-fexpensive-optimizations")
#pragma GCC optimize("-funsafe-loop-optimizations")
#pragma GCC optimize("inline-functions-called-once")
#pragma GCC optimize("-fdelete-null-pointer-checks")
#pragma G++ optimize(1)
#pragma G++ optimize(2)
#pragma G++ optimize(3)
#pragma G++ optimize("Ofast")
#pragma G++ optimize("inline")
#pragma G++ optimize("-fgcse")
#pragma G++ optimize("-fgcse-lm")
#pragma G++ optimize("-fipa-sra")
#pragma G++ optimize("-ftree-pre")
#pragma G++ optimize("-ftree-vrp")
#pragma G++ optimize("-fpeephole2")
#pragma G++ optimize("-ffast-math")
#pragma G++ optimize("-fsched-spec")
#pragma G++ optimize("unroll-loops")
#pragma G++ optimize("-falign-jumps")
#pragma G++ optimize("-falign-loops")
#pragma G++ optimize("-falign-labels")
#pragma G++ optimize("-fdevirtualize")
#pragma G++ optimize("-fcaller-saves")
#pragma G++ optimize("-fcrossjumping")
#pragma G++ optimize("-fthread-jumps")
#pragma G++ optimize("-funroll-loops")
#pragma G++ optimize("-fwhole-program")
#pragma G++ optimize("-freorder-blocks")
#pragma G++ optimize("-fschedule-insns")
#pragma G++ optimize("inline-functions")
#pragma G++ optimize("-ftree-tail-merge")
#pragma G++ optimize("-fschedule-insns2")
#pragma G++ optimize("-fstrict-aliasing")
#pragma G++ optimize("-fstrict-overflow")
#pragma G++ optimize("-falign-functions")
#pragma G++ optimize("-fcse-skip-blocks")
#pragma G++ optimize("-fcse-follow-jumps")
#pragma G++ optimize("-fsched-interblock")
#pragma G++ optimize("-fpartial-inlining")
#pragma G++ optimize("no-stack-protector")
#pragma G++ optimize("-freorder-functions")
#pragma G++ optimize("-findirect-inlining")
#pragma G++ optimize("-frerun-cse-after-loop")
#pragma G++ optimize("inline-small-functions")
#pragma G++ optimize("-finline-small-functions")
#pragma G++ optimize("-ftree-switch-conversion")
#pragma G++ optimize("-foptimize-sibling-calls")
#pragma G++ optimize("-fexpensive-optimizations")
#pragma G++ optimize("-funsafe-loop-optimizations")
#pragma G++ optimize("inline-functions-called-once")
#pragma G++ optimize("-fdelete-null-pointer-checks")
#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <queue>
#define ll long long
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
using namespace std;
const int N = 1.5e5+1,M = 1.5e7+1;
int len[N],son[N][26],n,tot,cnt,sum,lim;
int hd[M],rh[M],nex[M],q[N],pos[N];
bool rev;
char *s[N],tmp[M];
struct node{bool vis;int tag,c,id,d,fail;}t[M];
inline int get(int r,int c)
{
    while(1)
    {
        if(t[r].c == c)return t[r].id;
        if(t[r].c == -2&&son[t[r].id][c])return son[t[r].id][c];
        if(r == 1)return 1;
        r = t[r].fail;
    }
}
inline int ins(int u,int c,int d)
{
    register int v;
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
inline void build()
{
    t[cnt = tot = 1] = {0,0,-2,1,0,1};
    lim = M;
    for(register int i = 1;i <= n;i++)pos[i] = 1,q[i] = i,lim = min(lim,len[i]);
    for(register int d = 1,m = n;m;d++)
    {
        int k = 0;
        for(register int j = 1;j <= m;j++)
        {
            register int i = q[j];
            pos[i] = ins(pos[i],s[i][d]-'a',d);
            if(d == len[i])t[pos[i]].tag++;
            else q[++k] = i;
        }
        m = k;
    }
}
inline void put(int u,int k)
{
    while(u != 1&&t[u].fail >= 0)
    {
        register int v = t[u].fail,w = min(k,t[u].d);
        if(!rev&&v != 1)nex[u] = rh[v],rh[v] = u;
        t[u].fail = ~hd[w];hd[w] = u;
        u = v;
    }
}
inline void up(int u,int k)
{
    register int r = 0;q[++r] = u;
    while(r)
    {
        u = q[r--];
        if(t[u].vis)continue;
        t[u].vis = 1;
        if(t[u].tag)cnt += t[u].tag,put(u,k);
        if(rev)for(int v = rh[u];v;v = nex[v])q[++r] = v;
        else if(t[u].c >= 0)q[++r] = t[u].id;
        else if(t[u].c == -2)
            for(register int i = 0,v;i < 26;i++)
                if(v = son[t[u].id][i])q[++r] = v;
    }
}
inline int solve(int k)
{
    cnt = 0;memset(hd,0,sizeof(int)*(k+1));
    put(pos[1],k);
    for(;k;k--)while(hd[k])
    {
        register int u = hd[k];hd[k] = ~t[u].fail;up(u,k);
        if(cnt == n)return k;
    }
    return 0;
}
inline void op()
{
    rev = 1;
    for(register int u = 1;u <= tot;u++)
    {
        t[u].vis = 0;
        register int p = u==1||t[u].tag||rh[u]?u:t[u].fail;
        if(t[u].c >= 0)t[t[u].id].fail = p;
        else if(t[u].c == -2)
            for(int i = 0,v;i < 26;i++)
                if(v = son[t[u].id][i])t[v].fail = p;
    }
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
//     freopen(".in","r",stdin);
    // freopen(".out","w",stdout);
    n = rd();
    for(int i = 1;i <= n;i++)
        s[i] = tmp+sum,rds(s[i],len[i]),sum += len[i];
    build();int res = solve(lim);
    op();res = solve(res);
    cout << res << endl;
    return 0;
}