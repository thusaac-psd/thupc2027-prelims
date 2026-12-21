#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <queue>
#define ll long long
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
using namespace std;
const int N = 1.5e5+5,M = 1.5e7+5;
int len[N],son[N][26],n,tot,cnt,sum,hd[M];
char *s[N],tmp[M];
struct node{bool vis;int tag,c,id,d,fail;}t[M];
int ins(char *s,int len)
{
    int r = 1;
    for(int i = 1;i <= len;i++)
    {
        int c = s[i]-'a';
        if(!~t[r].c)t[r].c = c,t[r].id = ++tot,r = tot;
        else if(t[r].c == -2)
        {
            int &nex = son[t[r].id][c];
            if(!nex)nex = ++tot;
            r = nex;
        }
        else if(c == t[r].c)r = t[r].id;
        else
        {
            son[++cnt][t[r].c] = t[r].id;
            son[cnt][c] = ++tot;
            t[r].c = -2;t[r].id = cnt;r = tot;
        }
        t[r].d = i;
    }
    return t[r].tag++,r;
}
queue<int> q;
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
void bfs()
{
    for(int i = 0,r;i < 26;i++)
        if(r = son[1][i])q.push(r),t[r].fail = 1;
    while(!q.empty())
    {
        int u = q.front(),fail = t[u].fail,r;q.pop();
        if(t[u].c >= 0)t[r = t[u].id].fail = get(fail,t[u].c),q.push(r);
        else if(t[u].c == -2)
            for(int i = 0;i < 26;i++)if(r = son[t[u].id][i])
                q.push(r),t[r].fail = get(fail,i);
    }
}
void put(int u,int k)
{
    while(u != 1&&t[u].fail >= 0)
    {
        int v = t[u].fail,w = min(k,t[u].d);
        t[u].fail = ~hd[w];hd[w] = u;
        u = v;
    }
}
void up(int u,int k)
{
    q.push(u);
    while(!q.empty())
    {
        u = q.front();q.pop();
        if(t[u].vis)continue;
        t[u].vis = 1;
        if(t[u].tag)cnt += t[u].tag,put(u,k);
        if(t[u].c >= 0)q.push(t[u].id);
        else if(t[u].c == -2)
            for(int i = 0,r;i < 26;i++)
                if(r = son[t[u].id][i])q.push(r);
    }
}
int solve()
{
    for(int i = 0;i <= sum+1;i++)t[i] = {0,0,-1,0,0,0},hd[i] = 0;
    for(int i = 1;i <= n+1;i++)memset(son[i],0,sizeof son[i]);
    t[cnt = tot = 1] = {0,0,-2,1,0,1};
    int lim = M;int st = 0;
    for(int i = 1;i <= n;i++)
    {
        int x = ins(s[i],len[i]);lim = min(lim,len[i]);
        if(i == 1)st = x;
    }
    bfs();cnt = 0;up(st,lim);
    for(int k = lim;k;k--)while(hd[k])
    {
        int u = hd[k];hd[k] = ~t[u].fail;
        up(u,k);
        if(cnt == n)return k;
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
    int res = solve();
    for(int i = 1;i <= n;i++)reverse(s[i]+1,s[i]+len[i]+1);
    cout << min(res,solve()) << endl;
    return 0;
}