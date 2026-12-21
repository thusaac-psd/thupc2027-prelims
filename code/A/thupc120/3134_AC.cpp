// @author       fkxr(luogu uid = 995934)
#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(),x.end()
#define mset(x,k) memset(x,k,sizeof(x))
char buf[1 << 20], *p1 = buf, *p2 = buf;
//#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?EOF:*p1++)
#define times(a,b,m) (c=(ull)a*b-(ull)((long double)a/m*b+0.5L)*m,c<m?c:m+c)
using namespace std;using pii=pair<int,int>;using ull=unsigned long long;namespace fastIO{constexpr bool IsWhiteSpace(char x){return x=='\r'||x=='\n'||x==' ';}template<typename T>inline void read(T&a){a=0;char ch=getchar();bool ok=0;for(;ch<'0'||ch>'9';)ok^=(ch=='-'),ch=getchar();for(;ch>='0'&&ch<='9';)a=(a<<1)+(a<<3)+(ch^48),ch=getchar();if(ok)a=-a;}inline void read(char&ch){ch=getchar();for(;IsWhiteSpace(ch);)ch=getchar();}inline void read(string&s){s="";char ch=getchar();for(;IsWhiteSpace(ch);)ch=getchar();for(;!(IsWhiteSpace(ch)||ch==EOF);)s.push_back(ch),ch=getchar();}template<typename T>inline void write(T a){if(a==0){putchar('0');return;}char ch[20];int till=0;if(a<0){putchar('-');for(;a;)ch[till++]=-(a%10),a/=10;}else for(;a;)ch[till++]=a%10,a/=10;for(;till;)putchar(ch[--till]^48);}inline void write(const char ch){putchar(ch);}inline void write(const string s){for(int i=0;i<s.size();i++)putchar(s[i]);}inline void write(const char*a){while(*a)putchar(*a++);}struct FIOstream
{template<typename T> inline FIOstream operator>>(T&x){read(x);return{};}template<typename T> inline FIOstream operator<<(const T&x){write(x);return{};}}FIO;template<typename T>void read(T l,T r){for(;l!=r;FIO>>*(l++));}template<typename T>void print(T l,T r,string end="\n"){for(;l!=r;FIO<<*(l++),putchar(' '));FIO<<end;}template<typename T>void println(T l,T r,string end=""){for(;l!=r;FIO<<*(l++),putchar('\n'));FIO<<end;}inline void YN(bool ans){FIO<<(ans?"YES\n":"NO\n");}inline void yn(bool ans){FIO<<(ans?"yes\n":"no\n");}inline void Yn(bool ans){FIO<<(ans?"Yes\n":"No\n");}}using namespace fastIO;auto&in=FIO;auto&out=FIO;auto&eout=cerr;void Freopen(string s){freopen((s+".in").c_str(),"r",stdin);freopen((s+".out").c_str(),"w",stdout);}template<typename T,typename T1,typename T2>inline bool bt(T l,T2 x,T1 r){return l<=x&&x<=r;}namespace Maths{const int Suk[]={2,325,9375,28178,450775,9780504,1795265022};inline bool IP1(const int a){if(a<=5)return(a==2||a==3||a==5);if(a%2==0)return 0
;for(int i=3;i*i<=a;i+=2)if(a%i==0)return 0;return 1;}inline int power(int a,int b,const int mod=-1){ull c;int ans=1;if(mod==-1){for(;b;b>>=1){if(b&1)ans*=a;a*=a;}return ans;}for(;b;b>>=1){if(b&1)ans=times(ans,a,mod);a=times(a,a,mod);}return ans; }inline bool chk(const int n,int a,int b,int x){if(x>=n)return 1;ull c;int v=power(x,a,n);if(v==1)return 1;int j=1;for(;j<=b&&v!=n-1;++j)v=times(v,v,n);return(j<=b);}inline bool IP(int n){if(n<3||n%2==0)return n==2;if(n<=1e6){return IP1(n);}else{int a=n-1,b=0;for(;a%2==0;a>>=1,b++);for(int k:Suk)if(!chk(n,a,b,k))return 0;return 1;}}template<typename T> inline T gcd(T x,T y){if(!min(x=(x>0?x:-x),y=(y>0?y:-y)))return max(x,y);int i=__builtin_ctz(x),j=__builtin_ctz(y);x>>=i,y>>=j;if(i>j)i=j;for(;x;){if(x<y)swap(x,y);x-=y;x>>=__builtin_ctz(x);}return y<<i;}}using Maths::power;using Maths::IP;using Maths::gcd;struct bit{vector<int>c0,c1;int n;inline void init(int sz){n=sz;c0.assign(n+2,0);c1.assign(n+2,0);}inline void Add(vector<int>&c,int p,
int v){for(;p<=n;p+=p&-p)c[p]+=v;}inline int Sum(const vector<int>&c,int p){int t=0;for(;p;p-=p&-p)t+=c[p];return t;}inline int sum(int l,int r){return Sum(c0,r)*r-Sum(c1,r)-Sum(c0,l-1)*(l-1)+Sum(c1,l-1);}inline void add(int l,int r,int v){Add(c0,l,v);Add(c0,r+1,-v);Add(c1,l,(l-1)*v);Add(c1,r+1,-r*v);}};template<typename T>struct st{vector<int>lg;vector<vector<T>>f;inline void init(const vector<T>&c){int len=c.size()-1;lg.resize(len+2);for(int i=2;i<=len;i++)lg[i]=lg[i>>1]+1;f.clear();f.push_back(vector<T>(len+2));for(int i=1;i<=len;i++)f[0][i]=c[i];for(int j=1;(1<<j)<=len;j++){f.push_back(vector<T>(len+2));for(int i=1;i+(1<<j)-1<=len;i++){f[j][i]=max(f[j-1][i],f[j-1][i+(1<<(j-1))]);}}}inline T query(int l,int r){int j=lg[r-l+1];return max(f[j][l],f[j][r-(1<<j)+1]);}};struct dsu{vector<int>fa;dsu(int n):fa(n){iota(all(fa),0);}inline int find(int x){return fa[x]==x?x:fa[x]=fa[fa[x]]=fa[fa[fa[x]]]=find(fa[fa[fa[x]]]);}inline void unite(int x,int y){fa[find(x)]=find(y);}};
namespace MYcode{
    void work(){
        int T;in>>T;
        for(;T--;){
            vector<int>cnt(200);
            string a,b;in>>a>>b;
            for(auto i:a)cnt[i]++;
            for(auto i:b)cnt[i]--;
            bool flag=1;
            for(auto i:cnt){
                if(i%2!=0)flag=0;
            }out<<flag;
        }
    }
}signed main(){MYcode::work();return 0;}