#include<bits/stdc++.h>
#define int long long
#define fir first
#define sec second
using namespace std;
pair<int,int> ans[100005];
signed main()
{
	int n,cnt=0;
	cin>>n;
	for(int i=1;i+(n+1)/2-1<n;i++)
		ans[++cnt].fir=i,ans[cnt].sec=i+(n+1)/2-1;
	cout<<cnt<<endl;
	for(int i=1;i<=cnt;i++) cout<<ans[i].fir<<" "<<ans[i].sec<<endl;
	string s;
	cin>>s;
	int flag=1;
	for(int i=0;i<s.length();i++)
		if(s[i]=='1') flag=0;
	if(flag)
	{
		cout<<n<<endl;
		return 0;
	}
	if(s[0]=='1')
	{
		int sum=0;
		for(int i=0;i<s.length();i++)
			sum+=(s[i]=='1');
		cout<<sum<<endl;
		return 0;
	}
	for(int i=0;i<s.length();i++)
		if(s[i]=='1')
		{
			cout<<(n+1)/2+i<<endl;
			return 0;
		}
	return 0;
}