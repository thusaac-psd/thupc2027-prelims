#include<bits/stdc++.h>
#define ll long long

using namespace std;

const int N=1e5+10;
int n;
int m;
int a[N],b[N];

int main()
{
	cin>>n;
	cout<<n<<"\n";
	cout.flush();
	for(int i=1;i<=n;++i)
	{
		cout<<i<<" "<<i<<"\n";
		cout.flush();
	}
	
	string a;
	cin>>a;
	a=" "+a;
	for(int i=1;i<=n;++i)
	{
		if(a[i]=='1')
		{
			cout<<i;
			cout.flush();
			return 0;
		}
	}
	
	return 0;
}