#include<bits/stdc++.h>
using namespace std;
long long a,T,d[1000001],q,w,e,s,l,an,ans,v1[1000001],v2[1000001],b,cnt,fa[1000001],si[1000001];
struct p{long long q,w;};
struct pp{long long q,w,e;}g[1000001];
vector<p> qu[1000001],qu1[1000001],qu2[1000001];
bool cmp(pp qq,pp ww){return qq.e>ww.e;}
int find(int qq){return qq==fa[qq]?qq:fa[qq]=find(fa[qq]);}
int main()
{
    scanf("%lld%lld",&a,&b);
    for(int i=1;i<=b;i++)
    {
        scanf("%lld%lld%lld",&q,&w,&e);
        qu[q].push_back(p{w,e});
        qu1[w].push_back(p{q,e});
    }
    scanf("%lld%lld",&s,&l);
    for(int i=1;i<=l;i++)
    {
        scanf("%lld",&d[i]);
    }
    queue<int> quu;
    quu.push(s);v1[s]=1;
    while(!quu.empty())
    {
        int r=quu.front();quu.pop();
        for(int i=0;i<qu[r].size();i++)
        {
            int u=qu[r][i].q;
            if(!v1[u])
            {
                v1[u]=1;quu.push(u);
            }
        }
    }
    for(int i=1;i<=l;i++) quu.push(d[i]),v2[d[i]]=1;
    while(!quu.empty())
    {
        int r=quu.front();quu.pop();
        for(int i=0;i<qu1[r].size();i++)
        {
            int u=qu1[r][i].q;
            if(!v2[u])
            {
                v2[u]=1;quu.push(u);
            }
        }
    }
    for(int i=1;i<=a;i++)
    {
        for(int j=0;j<qu[i].size();j++)
        {
            if(v1[i]&&v2[qu[i][j].q])
            {
                g[++cnt]=pp{i,qu[i][j].q,qu[i][j].w};
            }
        }
    }
    sort(g+1,g+cnt+1,cmp);
    for(int i=1;i<=cnt;i++) an+=g[i].e;
    for(int i=1;i<=a;i++) fa[i]=i;
    for(int i=1;i<=l;i++) si[d[i]]=1;
    for(int i=1;i<=cnt;i++)
    {
        if(find(g[i].q)!=find(g[i].w)&&si[find(g[i].q)]+si[find(g[i].w)]<=1)
        {
            an-=g[i].e;
            si[find(g[i].w)]+=si[find(g[i].q)];
            fa[find(g[i].q)]=find(g[i].w);
        }
    }
    printf("%lld",an);
    return 0;
}