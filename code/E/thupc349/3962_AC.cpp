#include<bits/stdc++.h>
using namespace std;
int main()
{
	cin.tie(0)->sync_with_stdio(0);
	int n;cin>>n;
	int l=n/2;
	cout<<n-l<<endl;
	for(int i=1;i+l<=n;i++)
	{
		cout<<i<<' '<<i+l-1<<endl;
	}
	string s;
	cin>>s;
	if(s[0]=='1')
	{
		int lst=0;
		for(int j=1;j<s.size();j++)
		{
			if(s[j]=='1')lst=j;
		}
		cout<<lst+1<<endl;
	}
	else
	{
		int lst=n;
		for(int j=s.size()-1;~j;j--)
		{
			if(s[j]=='1')
			{
				lst=j+l;
			}
		}
		cout<<lst<<endl;
	}
}
