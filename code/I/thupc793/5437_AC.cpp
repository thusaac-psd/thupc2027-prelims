#include<cstdio>
#define int __int128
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
}struct point{int x,y;}p1,p2,p3,q1,q2,q3,a1,a2,a3,b1,b2;
point operator-(const point &a,const point &b){
	return (point){.x=a.x-b.x,.y=a.y-b.y};
}bool operator==(const point &a,const point &b){
	return a.x==b.x&&a.y==b.y;
}bool flag;int a,b,c,d,e,f,x,y,p,q;
signed main(){
	ROF(cse,qr(),1){
		p1.x=qr();p1.y=qr();
		p2.x=qr();p2.y=qr();
		p3.x=qr();p3.y=qr();
		q1.x=qr();q1.y=qr();
		q2.x=qr();q2.y=qr();
		q3.x=qr();q3.y=qr();
		a1=p2-p1;a2=p3-p2;a3=p1-p3;
		b1=q2-q1;b2=q3-q2;flag=false;
		if(a1==b1&&a2==b2)flag=true;
		if(a1==b1&&a3==b2)flag=true;
		if(a2==b1&&a1==b2)flag=true;
		if(a2==b1&&a3==b2)flag=true;
		if(a3==b1&&a1==b2)flag=true;
		if(a3==b1&&a2==b2)flag=true;
		if(!flag){printf("No\n");continue;}
		b1=a1-a2;b2=a2-a3;a1=q1-p1;
		a=b1.x;b=b2.x;c=a1.x;
		d=b1.y;e=b2.y;f=a1.y;
		if(a==0){
			if(c%b){printf("No\n");continue;}
			y=c/b;f-=e*y;
			if(f%d)printf("No\n");
			else printf("Yes\n");continue;
		}if(d==0){
			if(f%e){printf("No\n");continue;}
			y=f/e;c-=b*y;
			if(c%a)printf("No\n");
			else printf("Yes\n");continue;
		}p=b*d-a*e;q=c*d-a*f;
		if(q%p){printf("No\n");continue;}
		y=q/p;c-=b*y;
		if(c%a)printf("No\n");
		else printf("Yes\n");
	}return 0;
}