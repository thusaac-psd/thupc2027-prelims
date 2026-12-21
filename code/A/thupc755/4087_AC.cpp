#include<bits/stdc++.h>
using namespace std;
const int maxn=2e6+5;
string s,t;
int c[26];
void solve()
{
	memset(c,0,sizeof(c));
	cin>>s>>t;
	for(int i=0;i<s.size();i++)
	{
		c[s[i]-'a']^=1;
	}
	for(int i=0;i<t.size();i++)
	{
		c[t[i]-'a']^=1;
	}
	int sum=0;
	for(int i=0;i<=25;i++)
	{
		sum+=c[i];
	}
	cout<<(sum==0?1:0);
}
int main()
{
	cin.tie(nullptr);
	cout.tie(nullptr);
	ios::sync_with_stdio(0);
	int t;
	cin>>t;
	while(t--)
	{
		solve();
	}
}