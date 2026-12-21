#include <bits/stdc++.h>
using namespace std;
const int N = 1e5+5;
int n; 
signed main()
{
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	cin>>n;
	int m = (n+1)/2;
	cout<<m<<endl;
	for(int i = 1;i<=m;i++)
		cout<<i<<' '<<i+m-1<<endl;
	string s;
	cin>>s,s = ' '+s;
	for(int i = 1;i<m;i++)
	{
		if(s[i]=='1'&&s[i+1]=='0') return cout<<i<<endl,0;
		if(s[i]=='0'&&s[i+1]=='1') return cout<<i+m<<endl,0;
	}
	bool fl = 0;
	for(auto ch:s) fl|=(ch=='1');
	if(fl) cout<<(n+1)/2<<endl;
	else cout<<n<<endl;
	return 0;
}
