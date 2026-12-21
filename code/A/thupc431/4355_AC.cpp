#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define Suki ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
void solve()
{
	int n;
	string s;
	cin>>n;
	while(n--)
	{
		string a;
		string b;
		cin>>a>>b;
		map<int,int> cnt1,cnt2;
		for(int i=0;i<a.size();i++)
		{
			int c=a[i]-'a';
			cnt1[c]++;
		}
		for(int i=0;i<b.size();i++)
		{
			int c=b[i]-'a';
			cnt2[c]++;
		}
		int flag=1;
		for(int i=0;i<=25;i++)
		{
			if((cnt1[i]%2)^(cnt2[i]%2)==1)
			{
				flag=0;
				break;
			}
		}
		if(flag)s+='1';
		else s+='0';
	}
	cout<<s<<endl;
}
signed main()
{
	Suki;
	solve();
}