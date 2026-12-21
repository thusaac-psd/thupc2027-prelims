#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int n;
int main()
{
	cin>>n;
	cout<<(n+1)/2<<endl;
	int len=n/2;
	for(int i=1;i<=(n+1)/2;i++)
		cout<<i<<' '<<i+len-1<<endl;
	int ans=n;
	string s;
	cin>>s; 
	for(int i=1,fg=0,v;i<=(n+1)/2;i++)
	{
		v=s[i-1]-'0';
		if(i==1)
		{
			if(v==1)fg=1;
		}
		if(v==1&&fg)ans=i;
		if(!fg&&v)
		{
			ans=i+n/2-1;
			break;
		}
	}
	cout<<ans<<endl;
	return 0;
}