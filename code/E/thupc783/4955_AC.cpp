#include <bits/stdc++.h>
using namespace std;
int n;
char a[110000];
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<n/2;++i)
	{
		cout<<i+1<<' '<<(n/2)+(n/2)-i<<endl;
	}
	cout<<1<<' '<<n/2<<endl;
	if(n%2)
		cout<<n<<' '<<n<<endl;
	for(int i=1;i<=(n+1)/2;++i)
	{
		cin>>a[i];
	}
	if(a[(n+1)/2]=='1'&&n%2)
	{
		cout<<n<<endl;
		return 0;
	}
	int tmp=n/2;
	for(int i=1;i<((n+1)/2);++i)
	{
		if(a[i]=='0')
		{
			tmp=i;
			break;
		}
	}
	if(a[n/2]=='0')
		tmp=n/2+n/2-tmp+1;
	cout<<tmp<<endl; 
	return 0;
}
