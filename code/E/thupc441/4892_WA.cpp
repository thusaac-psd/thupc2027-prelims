#include <bits/stdc++.h>
using namespace std;
char a[100005];
int main()
{
	int n;
	cin>>n;
	int t;
	if(n%2)t=n/2+1;
	else t=n/2;
	cout<<t<<'\n';
	cout.flush();
	for(int i=1;i<=t;i++)
	{
		cout<<i<<' '<<i+t-1<<'\n';
		cout.flush();
	}
	for(int i=1;i<=t;i++)cin>>a[i];
	int now;
	if(a[1]=='1')now=2;
	else now=t+1;
	for(int i=2;i<=t;i++)
	{
		if(a[1]=='0'&&a[i]=='1')
		{
			cout<<now+i-2<<'\n';
			cout.flush();
			return 0;
		}
		else if(a[1]=='1'&&a[i]=='0')
		{
			cout<<now+i-3<<'\n';
			cout.flush();
			return 0;
		}
	}
	if(a[1]=='1')cout<<"1"<<'\n';
	else cout<<n<<'\n';
	cout.flush();
	return 0;
}