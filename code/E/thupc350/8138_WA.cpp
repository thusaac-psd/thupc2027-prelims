#include<bits/stdc++.h>
using namespace std;
int n;
signed main()
{
	cin>>n;
	if(n%2==0) n--;
	int ans=(n+1)/2;
	cout<<ans<<'\n';
	cout.flush();
	for(int i=1;i<=ans;i++)
	{
		cout<<i<<' '<<i+ans-1<<'\n';
		cout.flush();
	}
	string s;
	cin>>s;
	if(s=="0000") cout<<n+1,cout.flush();
	else
	{
		int cnt=0;
		for(int i=0;i<s.size();i++)
		{
			if(s[i]==s[1]) cnt++;
			else break;
		}
		if(s[1]=='0') cout<<cnt+ans;
		else cout<<cnt;
		cout.flush();
	}
	return 0;
}