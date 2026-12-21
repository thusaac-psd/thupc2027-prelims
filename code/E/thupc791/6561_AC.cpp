#include<bits/stdc++.h>
using namespace std;
int n,pre[100005];
int main()
{
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++)cout<<i<<" "<<i+(n-1)/2<<endl;
	fflush(stdout); 
	string s;
	cin>>s;
	s=" "+s;
	if((n%2==0) && (s[1]=='0' && s[(n+1)/2]=='0'))
	{
		cout<<n;
		fflush(stdout);
		return 0;
	}
	for(int i=(n+1)/2;i>=1;i--)
	{
		if(s[i]=='1')
		{
			if(i!=(n+1)/2)cout<<i;
			else for(int i=1;i<=(n+1)/2;i++)if(s[i]=='1'){cout<<i+(n-1)/2;break;}
			break; 
		}
	}
	fflush(stdout);
	return 0;
}