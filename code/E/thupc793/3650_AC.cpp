#include<cstdio>
#define MAXN 100002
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
}int n,m,x;char s[MAXN];
signed main(){
	n=qr();m=(n+1>>1);
	qw(m,'\n');
	FOR(i,1,m){
		qw(i,' ');qw(m+i-1,'\n');
	}fflush(stdout);
	scanf("%s",s+1);
	if(s[1]=='1'){
		FOR(i,1,m)if(s[i]=='1')++x;
		qw(x,'\n');fflush(stdout);return 0;
	}x=n+(1&n);FOR(i,1,m)if(s[i]=='1')--x;
	qw(x,'\n');fflush(stdout);return 0;
}