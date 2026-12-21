#include<cstdio>
#define int ll
#define MAXN 2000002
#define FOR(i,a,b) for(int i=(a);i<=(b);i=-~i)
#define fOR(i,a,b) for(int i=(a);i<(b);i=-~i)
#define ROF(i,a,b) for(int i=(a);i>=(b);i=~-i)
#define rOF(i,a,b) for(int i=(a);i>(b);i=~-i)
#define EDG(i,u) for(int i=hed[u];i;i=nxt[i])
using namespace std;
typedef long long ll;
const int M=998244353;
typedef unsigned long long ull;
int _abs(int a){return a<0?-a:a;}
int maxn(int a,int b){return a>b?a:b;}
int minn(int a,int b){return a<b?a:b;}
inline void updmx(int &x,int y){if(x<y)x=y;}
inline void updmn(int &x,int y){if(x>y)x=y;}
inline void add(int &x,int y){if((x+=y)>=M)x-=M;}
int gcd(int a,int b){return b?gcd(b,a%b):a;}
int qp(int a,int b){int ans=1;do{if(1&b)ans=ans*a%M;a=a*a%M;}while(b>>=1);return ans;}
char getc(){char ch=getchar();while(ch==' '||ch=='\n'||ch=='\r')ch=getchar();return ch;}
int qr(){
	char ch=getchar();int s=0,x=1;
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')x=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())s=s*10+ch-'0';return x*s;
}void qw(int a){if(a>9)qw(a/10);putchar(a%10+'0');}
void qw(int a,char ch){
	if(a<0){a=-a;putchar('-');}
	if(a>9)qw(a/10);putchar(a%10+'0');if(ch)putchar(ch);
}int n,a[MAXN],hed[MAXN],nxt[MAXN<<1],to[MAXN<<1],u,v,dp[MAXN],sc[MAXN],vl,ans;
void addedge(int id){nxt[id]=hed[u];to[hed[u]=id]=v;}
void dfs(int u,int fa){
	dp[u]=maxn(0,a[u]);sc[u]=0;EDG(i,u)if(to[i]!=fa){
		dfs(to[i],u);vl=dp[to[i]]+maxn(0,a[u]-a[to[i]]);
		if(dp[u]<vl){sc[u]=dp[u];dp[u]=vl;}
		else updmx(sc[u],vl);
	}
}void findans(int u,int fa){
	updmx(ans,dp[u]+maxn(0,-a[u]));
	int MX,SC;
	EDG(i,u)if(to[i]!=fa){
		if(dp[u]==dp[to[i]]+maxn(0,a[u]-a[to[i]]))vl=sc[u];
		else vl=dp[u];
		MX=dp[to[i]];SC=sc[to[i]];
		vl+=maxn(0,a[to[i]]-a[u]);
		if(dp[to[i]]<vl){sc[to[i]]=dp[to[i]];dp[to[i]]=vl;}
		else updmx(sc[to[i]],vl);
		findans(to[i],u);
		dp[to[i]]=MX;sc[to[i]]=SC;
	}
}signed main(){
	ROF(cse,qr(),1){
		n=qr();FOR(i,1,n)hed[i]=0;ans=0;
		FOR(i,1,n)a[i]=qr();
		fOR(i,1,n){
			u=qr();v=qr();addedge(i<<1);
			u^=v^=u^=v;addedge(i<<1|1);
		}dfs(1,1);findans(1,1);qw(ans,'\n');
	}return 0;
}