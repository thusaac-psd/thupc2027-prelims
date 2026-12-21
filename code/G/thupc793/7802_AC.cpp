#include<cstdio>
#include<vector>
#include<algorithm>
#define MAXN 300002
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
}int n,m,l,hed[MAXN],nxt[MAXN],to[MAXN],u[MAXN],v[MAXN],w[MAXN],id[MAXN],fa[MAXN],lst,nw;ll ans;
bool vs[MAXN],v2[MAXN];vector<int>sd[MAXN];
bool cmp(int a,int b){return w[a]>w[b];}
int getfa(int u){return fa[u]!=u?fa[u]=getfa(fa[u]):u;}
void dfs(int u){
	vs[u]=true;fOR(i,0,sd[u].size())
		if(!vs[sd[u][i]])dfs(sd[u][i]);
}signed main(){
	n=qr();m=qr();
	FOR(i,1,m){
		u[i]=qr();v[i]=qr();w[id[i]=i]=qr();
		sd[u[i]].push_back(v[i]);
	}dfs(qr());l=qr();
	FOR(i,1,n){
		sd[i].clear();
		v2[i]=vs[i];vs[fa[i]=i]=false;
	}FOR(i,1,m)sd[v[i]].push_back(u[i]);
	while(l--){
		if(!vs[nw=qr()])dfs(nw);
		if(lst)fa[lst]=nw;lst=nw;
	}FOR(i,1,n)vs[i]&=v2[i];
	sort(id+1,id+m+1,cmp);
	FOR(i,1,m)if(vs[u[id[i]]]&&vs[v[id[i]]]){
		ans+=w[id[i]];if(getfa(u[id[i]])==getfa(v[id[i]]))continue;
		ans-=w[id[i]];fa[getfa(u[id[i]])]=v[id[i]];
	}printf("%lld",ans);return 0;
}