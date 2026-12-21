#include <bits/stdc++.h>
using namespace std;
#define F fflush(stdout)
const int maxn=1e5+10;
int n,m,L[maxn],R[maxn];
char s[maxn];
inline void report(int x){printf("%d\n",x);F;exit(0);}
signed main()
{
	scanf("%d",&n);
	if(n<=3)
	{
		printf("%d\n",n-1);F;
		for(int i=1;i<=n-1;i++)printf("%d %d\n",i,i),F;
		scanf("%s",s+1);
		for(int i=1;i<n;i++)if(s[i]=='1')report(i);
		report(n);exit(0);
	}
	int ed=1;
	while(ed<n-1)
	{
		if(ed==1 || ed>=n-3)L[++m]=ed,R[m]=ed+1,ed++;
		else L[++m]=ed,R[m]=ed+2,ed+=2;
	}
	printf("%d\n",m);F;
	for(int i=1;i<=m;i++)printf("%d %d\n",L[i],R[i]),F;
	scanf("%s",s+1);
	for(int i=1;i<=m;i++)
	{
		if(s[i]=='0')continue;
		if(i==m)report(R[i]);
		else if(s[i+1]=='1')report(R[i]);
		else report(R[i]-1);
	}
	report(n);
	return 0;
}