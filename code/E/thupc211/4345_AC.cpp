#include<bits/stdc++.h>
#define LOCAL
namespace prework{
	const int SZ=(1<<20);
	char ibf[SZ],*p1,*p2;
	#define vci vector<int>
	#define pb push_back
	#define pii pair<int,int>
	#define ft first
	#define sc second
	#define fr(i,l,r,a...) for(int i=l,##a;i<=r;i++)
	#define gr(i,r,l,a...) for(int i=r,##a;i>=l;i--)
	#ifdef ONLINE_JUDGE
	#define FIO(iname,oname) void(0)
	#else
	#define FIO(iname,oname)\
	if(iname!="stdin") freopen(iname ".in", "r", stdin);\
	if(oname!="stdout") freopen(oname ".out", "w", stdout)
	#endif
	#ifndef LOCAL
	inline char gc(){return p1==p2&&(p2=(p1=ibf)+fread(ibf,1,SZ,stdin),p1==p2)?EOF:*p1++;}
	#elif __linux__
	#define gc getchar_unlocked
	#else
	#define gc _getchar_nolock
	#endif
	inline int read(){
		int x=0;char ch=gc();bool fg=0;
		while(!isdigit(ch)) fg^=(ch=='-'),ch=gc();
		while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch-'0'),ch=gc();
		return fg?~(x-1):x;
	}
}
using namespace std;
using namespace prework;
const int N=1e6+10;
int n,m;
char c[N];
signed main(){
	n=read(),m=(n+1)/2;
	printf("%d\n",m),fflush(stdout);
	fr(i,1,m) printf("%d %d\n",m-i+2,n-i+1),fflush(stdout);
	scanf("%s",c+1);
	int flg=0;
	fr(i,2,m) if(c[i]!=c[1]){
		if(c[1]=='0') printf("%d\n",m-i+2),flg=1;
		else printf("%d\n",n-i+2),flg=1; break;
	}
	if(!flg){
		if(c[1]=='1') printf("%d\n",m+1);
		else printf("1\n");
	}
	fflush(stdout);
	return 0;
}