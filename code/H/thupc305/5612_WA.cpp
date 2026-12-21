#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e6+10,M=4e6+10;
int T,n,ec,h[N],to[M],ne[M],fa[N],od[N];
int a[N],c[N],L[N],R[N];
inline int read()
{
    int x=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9')
    {
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9')
    {
        x=x*10+ch-'0';
        ch=getchar();
    }
    return x*f;
}
inline void ad(int u,int v)
{
    to[++ec]=v;
    ne[ec]=h[u];
    h[u]=ec;
}
signed main()
{
    T=read();
    while(T--)
    {
        n=read();
        for(int i=1;i<=n;i++) a[i]=read(),h[i]=0;
        ec=0;
        for(int i=1,u,v;i<n;i++)
        {
            u=read();
            v=read();
            ad(u,v);
            ad(v,u);
        }
        int tt=1;
        od[1]=1;
        fa[1]=0;
        for(int i=1;i<=tt;i++)
        {
            int u=od[i];
            for(int j=h[u];j;j=ne[j])
            {
                int v=to[j];
                if(v==fa[u]) continue;
                fa[v]=u;
                od[++tt]=v;
            }
        }
        for(int i=n;i;i--)
        {
            int u=od[i];
            int s=0,p1=0,p2=0,q1=0,q2=0;
            for(int j=h[u];j;j=ne[j])
            {
                int v=to[j];
                if(v==fa[u]) continue;
                s+=c[v];
                if(L[v]>0)
                {
                    if(L[v]>=p1) p2=p1,p1=L[v];
                    else if(L[v]>p2) p2=L[v];
                }
                if(R[v]<0)
                {
                    int w=-R[v];
                    if(w>=q1) q2=q1,q1=w;
                    else if(w>q2) q2=w;
                }
            }
            c[u]=s+p1+q1;
            L[u]=-a[u]-(p1-q2);
            R[u]=-a[u]-(p2-q1);
        }
        int da=c[1];
        if(L[1]>0) da+=L[1];
        else if(R[1]<0) da-=R[1];
        cout<<da<<endl;
    }
    return 0;
}