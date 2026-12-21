#include<bits/stdc++.h>
using namespace std;
int n,m;
string a;
int main()
{
	cin>>n;
	m=(n+1)/2;
	cout<<m<<"\n";
	for (int i=1;i<=m;i++)
	{
		cout<<i<<" "<<i+m-1<<"\n";
	}
	fflush(stdout);
	cin>>a;
	int cnt=0;
	for (int i=0;i<a.length();i++)
	{
		if (a[i]=='1') cnt++;
	}
	if (cnt==0) cout<<1;
	else if (cnt==m) cout<<m+1;
	else if (a[0]=='1') cout<<cnt;
	else cout<<2*m-cnt;
	return 0;
}
 