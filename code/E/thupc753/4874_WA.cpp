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
	cout<<(n+1)/2<<"\n";
	cout.flush();
	int len=n-(n+1)/2+1;
	for(int i=1;i<=(n+1)/2;++i)
	{
		cout<<i<<" "<<i+len-1<<"\n";
		cout.flush();
	}
	
	string a;
	cin>>a;
	a=" "+a;
	for(int i=1;i<=(n+1)/2;++i)
	{
		if(a[i]=='1'&&a[i+1]=='0')
		{
			cout<<i;
			cout.flush();
			return 0;
		}
//		if(i>len&&a[i]=='1'&&a[i-len]=='0'&&a[i+1]=='0')
//		{
//			cout<<i;
//			cout.flush();
//			return 0;
//		}
//		if(i+len<=n/2&&a[i]=='1'&&a[i-1]=='0'&&a[i+len]=='0')
//		{
//			cout<<i+len-1;
//			cout.flush();
//			return 0;
//		}
	}
	
	for(int i=1;i<(n+1)/2;++i)
	{
		if(a[i]=='0'&&a[i+1]=='1')
		{
			cout<<i+len;
			cout.flush();
			return 0;
		}
	}
	
	cout<<n/2+1;
	
	return 0;
}