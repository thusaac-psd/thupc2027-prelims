#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const LL N=1e5+10;
LL n,m;
char s[N];
int main()
{
	scanf("%lld",&n);
	LL m=(n+1)/2;
	printf("%lld\n",m);
	for(int i=1;i<=n/2;i++)
		printf("%d %lld\n",i,i+n/2-1);
	if(n&1) printf("%lld %lld\n",n,n);
	fflush(stdout);
	
	scanf("%s",s+1);
	LL res=0;
	if(n%2&&s[m]=='1') res=n;
	else
	{
		if(n&1) n--,m--;
		s[m+1]='3';
		for(int i=1;i<=m;i++)
		{
			if(s[i]!=s[i+1])
			{
				if(s[i]=='0') res=i+n/2;
				else res=i;
				break;
			}
		}
	}
	printf("%lld\n",res); fflush(stdout);
	return 0;
}
