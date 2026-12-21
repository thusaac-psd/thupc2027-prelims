#include<cstdio>
#define int ll
#define MAXN 2002
#define FOR(i,a,b) for(int i=(a);i<=(b);i=-~i)
#define fOR(i,a,b) for(int i=(a);i<(b);i=-~i)
#define ROF(i,a,b) for(int i=(a);i>=(b);i=~-i)
#define rOF(i,a,b) for(int i=(a);i>(b);i=~-i)
#define EDG(i,u) for(int i=hed[u];i;i=nxt[i])
using namespace std;
typedef long long ll;
const int M=1e9+7;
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
}int dv[MAXN],n,k,u,v,a[MAXN],hed[MAXN],nxt[MAXN<<1],to[MAXN<<1],dep[MAXN],st[MAXN],tp,ans,ml,cnt[MAXN];
void addedge(int id){nxt[id]=hed[u];to[hed[u]=id]=v;}
void dfs(int u,int fa){
	st[++tp]=u;
	if(k>0&&tp>k&&a[u]-a[v]==dep[u]-(k<<1)){
		if(dep[u]==(k<<1)&&u<v);
		else ++cnt[st[tp-k+1]];
	}EDG(i,u)if(to[i]!=fa){
		dep[to[i]]=dep[u]+1;
		dfs(to[i],u);
	}--tp;
}void dfs2(int u,int fa,int dep){
	if(fa&&a[u]==dep){
		add(ans,ml);add(ml,ml);
	}EDG(i,u)if(to[i]!=fa)dfs2(to[i],u,dep+1);
}void findans(int u,int ml){
	int vl=1;
	EDG(i,u)if(dep[to[i]]==dep[u]+1)vl=vl*(cnt[to[i]]+1)%M;
	add(ans,ml*(vl-1)%M);ml=ml*vl%M;
	EDG(i,u)if(dep[to[i]]==dep[u]+1)
		findans(to[i],ml*dv[cnt[to[i]]+1]%M);
}signed main(){
	dv[1]=1;fOR(i,2,MAXN)dv[i]=M-M/i*dv[M%i]%M;
	ROF(cse,qr(),1){
		ans=n=qr();k=qr();
		FOR(i,1,n)hed[i]=0;
		fOR(i,1,n){
			u=qr();v=qr();addedge(i<<1);
			u^=v^=u^=v;addedge(i<<1|1);
		}FOR(i,1,n)a[i]=qr();
		if((1&k)||(k>0)){
			FOR(i,1,n){
				dfs(i,dep[i]=0);
				FOR(j,i+1,n)if(_abs(a[i]-a[j])==dep[j]+k)++ans;
			}qw(ans,'\n');continue;
		}if(k==0){
			FOR(i,1,n){ml=1;dfs2(i,0,a[i]);}
			qw(ans,'\n');continue;
		}k=(-k)>>1;
		FOR(i,1,n){
			FOR(j,1,n)cnt[j]=0;
			dfs(v=i,dep[i]=0);ml=1;
			FOR(j,1,n)if(dep[j]==k)findans(j,1);
		}qw(ans,'\n');
	}return 0;
}