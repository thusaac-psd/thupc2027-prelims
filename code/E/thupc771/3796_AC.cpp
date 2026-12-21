#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
int n,v[N],m,l[N],r[N];
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=(n+1)/2;i++)m++,l[m]=i,r[m]=i+(n+1)/2-1;
	printf("%d\n",m),fflush(stdout);
	for(int i=1;i<=m;i++)printf("%d %d\n",l[i],r[i]),fflush(stdout);
	string s;cin>>s;
	for(int i=1;i<=m;i++)
	{
		if(s[i-1]=='0')v[l[i]]++,v[r[i]+1]--;
		else v[l[i]]--,v[r[i]+1]++,v[1]++;
	}
	for(int i=1;i<=n;i++)v[i]+=v[i-1];
	for(int i=1;i<=n;i++)if(!v[i])printf("%d\n",i),fflush(stdout);
	return 0;
}