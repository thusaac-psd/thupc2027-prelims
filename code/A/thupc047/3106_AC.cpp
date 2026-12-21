#include<bits/stdc++.h>
using namespace std;

int T=1;
int t[28];
inline void solve()
{
	for(int i=0;i<26;++i)t[i]=0;
	string a,b;cin>>a>>b;
	for(auto it:a)t[it-'a']^=1;
	for(auto it:b)t[it-'a']^=1;
	for(int i=0;i<26;++i)if(t[i]!=0){cout<<0;return;}
	cout<<1;
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>T;
	while(T--)solve();
	return 0;
}