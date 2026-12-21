#include <bits/stdc++.h>

#define N 100005

using namespace std;

int a[N],s[N];

int main()
{
	int i,n,m;
	cin>>n;
	m=(n+1)/2;
	cout<<m<<endl;
	for(i=1;i<=m;++i)
		cout<<i<<" "<<i+m-1<<endl;
	for(i=1;i<=m;++i)
	{
		scanf("%1d",&a[i]);
		if(a[i]==1){++s[i];--s[i+m];}
		else{++s[1];--s[i];++s[i+m];}
	}
	for(i=1;i<=n;++i)
		s[i]+=s[i-1];
	for(i=1;i<=n;++i)
		if(s[i]==m)
			cout<<i<<endl;
	return 0;
}