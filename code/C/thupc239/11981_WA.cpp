#include<bits/stdc++.h>
#define PII pair<int,int>
#define LDB long double
#define LL long long
#define ULL unsigned long long
#define comp complex<double>
//#define int long long
//#define int __int128
//const int mod=1e9+7;
//const int mod=998244353;
const LL inf=0x3f3f3f3f,INF=0x3f3f3f3f3f3f3f3f,Inf=0x66ccff66ccff;
const double pi=acos(-1);
namespace FastIO{
	inline int read(int mod=0){
		int x=0,f=1;char ch=getchar();
		if(mod==0){while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}while(ch>='0'&&ch<='9'){x=x*10+ch-48;ch=getchar();}}
		else{while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}while(ch>='0'&&ch<='9'){x=(x*10%mod+ch-48)%mod;ch=getchar();}}
		return x*f;}
	void _write(int x){if(!x)return;_write(x/10),putchar('0'+x%10);}
	inline void write(int x){
		if(x==0){putchar('0');return;}
		else if(x<0)putchar('-'),x=-x;
		_write(x);}
}
namespace FlushIO{
	#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
	char buf[1<<23],*p1=buf,*p2=buf,obuf[1<<23],*O=obuf;
	inline int read(){
		int x=0,f=1;char ch=getchar();
		while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}while(ch>='0'&&ch<='9'){x=x*10+ch-48;ch=getchar();}
		return x*f;}
	#undef getchar
}//8(:D
using namespace FastIO;
//using namespace FlushIO;
using namespace std;
signed main(){
	printf("¹þ¹þ¹þ¹þÎÒÃÇ¿´´í½»»¥·½Ê½¿÷ÁË1h·£Ê±¹þ¹þ¹þ¹þ\n");
	return 0;
}
