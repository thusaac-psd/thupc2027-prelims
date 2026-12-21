#include<bits/stdc++.h>
#include <ext/pb_ds/hash_policy.hpp>
#include <ext/pb_ds/assoc_container.hpp>
#define ull long long
using namespace std;
namespace IO{
    const int BUF=1<<21;
    char buff[BUF],*p1=buff,*p2=buff;
    #define gc() (p1==p2&&(p2=((p1=buff)+fread(buff,1,BUF,stdin)),p1==p2)?EOF:*p1++)
    template<typename T>inline void read(T &x){
        char ch=gc();x=0;int f=1;
        while(!isdigit(ch)){if(ch=='-')f=-1;ch=gc();}
        while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch^48),ch=gc();
        x*=f;
    }
    char obuf[BUF],*p3=obuf;
    inline void pc(char ch){
        if(p3-obuf<BUF) *p3++=ch;
        else fwrite(obuf,p3-obuf,1,stdout),p3=obuf,*p3++=ch;
    }
    inline void put(const char *s){while(*s) pc(*s),++s;}
    char ch[64];int ctop;
    template<typename T>inline void print(T x){
        if(x<0) x=~x+1,pc('-');
        if(!x) return pc(48);
        while(x) ch[++ctop]=x%10^48,x/=10;
        while(ctop) pc(ch[ctop--]);
    }
    inline void flush(){fwrite(obuf,p3-obuf,1,stdout);p3=obuf;}
}
using namespace IO;
using namespace __gnu_pbds;
#define ll long long
const int N=1.5e5+10,M=1.5e7+N+10;
const int mod=998244853,base=1331;
string s[N];
int p[N];
int Pow[M];
vector<int> ft[N],bk[N];
int n;const int P=8388607;
struct Hash
{
    
    array<int,3> c[P];
  
    int& get(int t,int x)
    {
        int p=x&P;
        while(c[p][2]==t&&c[p][0]!=x) p=p+1==P?0:p+1;
        c[p][2]=t,c[p][0]=x;
        return c[p][1];
    }
    int get2(int t,int x)
    {
        int p=x&P;
        while(c[p][2]==t&&c[p][0]!=x) p=p+1==P?0:p+1;
        return c[p][0]==x?c[p][1]:-1;
    }
}hsh;
struct Graph
{
    struct node{int to,nxt;}e[2*M];
    int head[M],cnt;
    int tot;
    bool book[M];
    queue<int> q;
    inline void BFS(){
        while(!q.empty()){
            int x=q.front();q.pop();
            tot+=(x<=n);
            for(int i=head[x];i;i=e[i].nxt) if(!book[e[i].to]) book[e[i].to]=1,q.push(e[i].to);
            head[x]=0;
        }
    }
   
    void link(int x,int y)
    {
        if(book[x]){
            if(!book[y]) book[y]=1,q.push(y),BFS();
        }
        else 
        {
            e[++cnt]={y,head[x]};
            head[x]=cnt;
        }
    }
    void init(){book[1]=1,tot=1;}
}A,B;
char s1[M];
int main()
{freopen("1.in","r",stdin);
  //  ios::sync_with_stdio(0);
  //  cin.tie(0),cout.tie(0);
   read(n);
    for(int i=1;i<=n;i++){
        char ch=gc();
        while(ch<'a'||ch>'z') ch=gc();
        int le=0;
        while('a'<=ch&&ch<='z') s1[le++]=ch,ch=gc();
          s[i].resize(le);
          for(int j=0;j<le;++j) s[i][j]=s1[j];
        p[i]=i;
    }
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
            int &id=hsh.get(d,ft[p[i]][d]);
            if(!id) id=++dot;
          
            A.link(id,p[i]);
            B.link(p[i],id);
        }
        for(int i=1;i<=n&&s[p[i]].size()>=d;i++)
        {
            int id=hsh.get2(d,bk[p[i]][d]);
            if(id!=-1)
            {
                A.link(p[i],id);
                B.link(id,p[i]);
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