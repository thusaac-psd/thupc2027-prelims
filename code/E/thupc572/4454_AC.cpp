#include<bits/stdc++.h>
using namespace std;
const int N=100010;

int n;
char ch[N];

int main()
{
	cin>>n;
	int m=(n+1)>>1;
	cout<<m<<endl;
	for (int i=1;i<=m;i++)
	{
		cout<<i<<" "<<i+m-1<<endl;
	}
	cin>>ch+1;
	if (ch[1]=='1')
	{
		for (int i=1;i<=m;i++)
		{
			if (ch[i]=='0')
			{
				cout<<i-1<<endl;
				return 0;
			}
		}
		cout<<m<<endl;
		return 0;
	}
	for (int i=2;i<=m;i++)
	{
		if (ch[i]=='1')
		{
			cout<<i+m-1<<endl;
			return 0;
		}
	}
	cout<<n<<endl;
	return 0;
}