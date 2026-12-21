#include<bits/stdc++.h>
using namespace std;
int n,c[1000005];
int main()
{
	cin>>n;
	cout<<(n+1)/2<<"\n";
	for(int i=2;i<=(n+1)/2+1;i++) cout<<i<<" "<<min(n,i+(n+1)/2-1)<<"\n";
	int z=(n+1)/2;
	string s;cin>>s;
	s="%"+s;
	int pos=0;
	for(int i=z;i>=1;i--)
	{
		if(s[i]!=s[z])
		{
			pos=i+1;
			break;
		}
	}
	if(s[z]=='0')
	{
		if(pos==0) cout<<1<<"\n";
		else cout<<pos<<"\n";
	}
	else
	{
		if(pos==0) cout<<(n+1)/2+1<<"\n";
		else cout<<(n+1)/2+pos<<"\n";
	}
	return 0;
}