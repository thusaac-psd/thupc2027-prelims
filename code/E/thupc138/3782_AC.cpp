#include<bits/stdc++.h>
using namespace std;
int read()
{
	int x=0,fl=1;
	char c=getchar();
	while (c!='-'&&(c<'0'||c>'9')) c=getchar();
	if (c=='-')
	{
		fl=-1;
		c=getchar();
	}
	while (c>='0'&&c<='9')
	{
		x=x*10+c-'0';
		c=getchar();
	}
	return x*fl;
}
int n,m;
int main()
{
	cin>>n;
	m=n/2;
	if (n%2)
	{
		m++;
	}
	cout<<m<<endl;
	for (int i=1;i<=m;i++)
	{
		cout<<i<<' '<<i+(n+1)/2-1<<endl;
	}
	fflush(stdout);
	string s;
	cin>>s;
	int cnt=0;
	for (int i=1;i<=m;i++) if (s[i-1]=='0') cnt++;
	if (cnt==m)
	{
		cout<<n<<endl;
		fflush(stdout);
		return 0;
	}
	if (s[0]=='1')
	{
		cout<<m-cnt<<endl;
		fflush(stdout);
		return 0;
	}
	cout<<m+cnt<<endl;
	return 0;
}