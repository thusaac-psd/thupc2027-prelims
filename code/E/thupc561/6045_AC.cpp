#include<bits/stdc++.h>
#define int long long
using namespace std;

string s;
int n;

void solve()
{
	cin>>n;
	cout<<(n+1)/2<<endl;
	if(n==2)
	{
		cout<<"1 1"<<endl;
		cin>>s;
		if(s[0]=='0')
		{
			cout<<2<<endl;
		}
		else cout<<1<<endl;
		return;
	}
	cout<<"1 2"<<endl;
	for(int i=2;i+2<n;i+=2)
	{
		cout<<i<<" "<<i+2<<endl;
	}
	if(n&1)
	{
		cout<<n-1<<" "<<n<<endl;
	}
	else 
	{
		cout<<n-2<<" "<<n-1<<endl;
	}
	cin>>s;
	s=" "+s;
	if(n%2==0)
	{
		n--;
		bool f=0;
		for(int i=1;i<=(n+1)/2;i++)
		{
			if(s[i]=='1') f=1;
		}
		if(!f)
		{
			cout<<n+1<<endl;
			return;
		}
	}
	for(int i=1;i<=(n+1)/2;i++)
	{
		if(s[i]=='1')
		{
			if(i==(n+1)/2)
			{
				cout<<n<<endl;
				return;
			}
			if(s[i+1]=='1')
			{
				cout<<i*2<<endl;
				return;
			}
			cout<<i*2-1<<endl;
			return;
		}
	}
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
   	int t=1;
   	while(t--)
   	{
   		solve();
	}
    
    
    return 0;
}