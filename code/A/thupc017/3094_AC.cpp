#include<bits/stdc++.h>
#define int long long
#pragma GCC optimize("Ofast")
using namespace std;
int t[26],n;
void test()
{
	for(int i=0;i<26;i++)
		t[i]=0;
	string a,b;
	cin>>a>>b;
	for(int i=0;i<a.size();i++)
		t[a[i]-'a']++;
	for(int i=0;i<b.size();i++)
		t[b[i]-'a']++;
	for(int i=0;i<26;i++)
		if(t[i]&1)
		{
			cout<<"0";
			return;
		}
	cout<<"1";
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>t;
	for(int i=1;i<=t;i++)
		test();
}