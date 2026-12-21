#include<bits/stdc++.h>
#include<bits/extc++.h>
#pragma GCC optimize("Ofast,no-stack-protector,fast-math",3)
#define ull long long
using namespace std;
using namespace __gnu_pbds;
const int N=1.5e5+10,M=1.5e7+N+10;
const int mod=998244853,base=1331;
string s[N];
int p[N];
int Pow[M];
vector<int> ft[N],bk[N];
int n;
int que[M],hd,tl;
struct Graph
{
    struct node{int to,nxt;}e[2*M];
    int head[M],cnt;
    int tot;
    bool book[M];
    inline void BFS(){
        while(hd<=tl)
        {
            int x=que[hd++];
            tot+=(x<=n);
            for(int i=head[x];i;i=e[i].nxt) 
                if(!book[e[i].to]) 
                    book[e[i].to]=1,que[++tl]=e[i].to;
            head[x]=0;
        }
    }
    void link(int x,int y)
    {
        if(book[x]){
            if(!book[y]) book[y]=1,hd=tl=1,que[tl]=y,BFS();
        }
        else 
        {
            e[++cnt]={y,head[x]};
            head[x]=cnt;
        }
    }
    void init(){book[1]=1,tot=1;}
}A,B;
int main()
{
    freopen("1.in","r",stdin);
    freopen("1.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>s[i],p[i]=i;
    Pow[0]=1;
    for(int i=1;i<=1.5e7;i++) Pow[i]=(ull)Pow[i-1]*base%mod;
    for(int i=1;i<=n;i++)
    {
        int m=s[i].size();
        ft[i].resize(m+1),bk[i].resize(m+1);
        for(int j=1;j<=m;j++) ft[i][j]=((ull)ft[i][j-1]*base+s[i][j-1])%mod;
        for(int j=1;j<=m;j++) bk[i][j]=(bk[i][j-1]+(ull)Pow[j-1]*s[i][m-j])%mod;
    }
    sort(p+1,p+1+n,[&](int x,int y){return s[x].size()>s[y].size();});
    int dot=n;
    A.init(),B.init();
    for(int d=s[p[1]].size();d;d--)
    {
        gp_hash_table<int,int> mp;
        for(int i=1;i<=n&&s[p[i]].size()>=d;i++)
        {
            int& v=mp[ft[p[i]][d]];
            if(!v) v=++dot;
            A.link(v,p[i]),B.link(p[i],v);
        }
        for(int i=1;i<=n&&s[p[i]].size()>=d;i++)
        {
            auto it=mp.find(bk[p[i]][d]);
            if(it!=mp.end())
            {
                A.link(p[i],it->second);
                B.link(it->second,p[i]);
            }
        }
        if(A.tot==n&&B.tot==n)
        {
            cout<<d<<'\n';
            return 0;
        }
    }
    cout<<0<<'\n';
    return 0;
}