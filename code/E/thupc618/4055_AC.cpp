#include <bits/stdc++.h>
using namespace std;
const int N=2e5+5;
#define For(i,a,b) for(int i=(a);i<=(b);i++)
int read() { int x=0; scanf("%d",&x); return x; }
#define fls() fflush(stdout)
int n;
int m;
char ch[N];
struct _N
{
	int l,r;
}a[N];
int b[N];
int get()
{
	if(n==2)
	{
		if(b[1]) return 2;
		return 1;
	}
	For(i,2,m)
	{
		if(b[i]&&b[i-1])  return a[i].l;
	}
	For(i,2,m-1) if(b[i]&&!b[i-1]&&!b[i+1]) return a[i].l+1;
	if(m>1&&b[m]&&!b[m-1]) return n;
	if(b[1]&&!b[2]) return 2;
	return 1;
}
int main()
{
	n=read();
	m=(n+1)/2;
	printf("%d\n",m);
	For(i,1,m)
	{
		int l=i*2-1;
		if(i==1) l=2;
		int r=i*2+1;
		if(i==m) r--;
		r=min(r,n);
		a[i]=(_N){l,r};
		printf("%d %d\n",l,r);
	}
	fls();
	scanf("%s",&ch[1]);
	For(i,1,m) b[i]=ch[i]-'0';
	printf("%d\n",get());
	return 0;
}