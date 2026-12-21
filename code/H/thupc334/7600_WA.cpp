#include<bits/stdc++.h>
using namespace std;
long long read()
{
    long long x=0;
    short f=1;
    char c=getchar();
    while(c<'0'||c>'9')
    {
        if(c=='-')
        {
            f*=-1;
        }
        c=getchar();
    }
    while(c>='0'&&c<='9')
    {
        x=x*10+c-'0';
        c=getchar();
    }
    return x*f;
}
void wit(long long x)
{
    if(x==0)
    {
        return ;
    }
    wit(x/10);
    putchar(x%10+'0');
    return ;
}
void write(long long x,bool edl)
{
    if(x<=0)
    {
        if(x==0)
        {
            putchar('0');
        }else{
            putchar('-');
            wit(x*(-1));
        }
    }else{
        wit(x);
    }
    if(edl)
    {
        putchar('\n');
    }else{
        putchar(' ');
    }
    return ;
}
void test(bool ext)
{
    puts("TEST");
    if(ext)
    {
        exit(0);
    }
    return ;
}
const int N=2e6+5;
int n;
long long a[N],d[N],dp1[N],dp2[N],ans;
vector<int>e[N],son[N];
bitset<N>re;
void buildtree(int p,int lasval)
{
    re[p]=true;
    d[p]=a[p]-lasval;
    for(int i=0;i<e[p].size();i++)
    {
        if(!re[e[p][i]])
        {
            son[p].push_back(e[p][i]);
            buildtree(e[p][i],a[p]);
        }
    }
    return ;
}
void st(long long &a1,long long &a2,long long val)
{
    long long a[3]={a1,a2,val};
    sort(a,a+3);
    a1=a[2];
    a2=a[1];
    return ;
}
void f(int p)
{
    long long val1max=0,val1max1=0,val2max=0,val2max1=0,k1;
    for(int i=0;i<son[p].size();i++)
    {
        f(son[p][i]);
        st(val1max,val1max1,dp1[son[p][i]]);
        st(val2max,val2max1,dp2[son[p][i]]);
    }
    ans+=val1max1;
    ans+=val2max1;
    d[p]=d[p]-val1max1+val2max1;
    // write(p,false);
    // write(val1max,false);
    // write(val1max1,false);
    // write(val2max,false);
    // write(val2max1,false);
    // write(d[p],true);
    if(d[p]>=0)
    {
        k1=min(val1max-val1max1,d[p]);
        ans+=k1;
        dp2[p]=val2max-val2max1+(d[p]-k1);
        dp1[p]=val1max-val1max1-k1;
    }else{
        k1=min(val2max-val2max1,-d[p]);
        ans+=k1;
        dp1[p]=val1max-val1max1+(-d[p]-k1);
        dp2[p]=val2max-val2max1-k1;
    }
    return ;
}
int main()
{
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    int t=read(),u,v;
    for(int i1=1;i1<=t;i1++)
    {
        n=read();
        for(int i=1;i<=n;i++)
        {
            a[i]=read();
            e[i].clear();
            son[i].clear();
            re[i]=false;
        }
        for(int i=1;i<n;i++)
        {
            u=read();
            v=read();
            e[u].push_back(v);
            e[v].push_back(u);
        }
        buildtree(1,0);
        ans=0;
        f(1);
        ans+=dp1[1];
        ans+=dp2[1];
        write(ans,true);
    }
    return 0;
}