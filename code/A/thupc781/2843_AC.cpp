#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
string s;
ll a[26];
int main()
{
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	ll T;
	cin>>T;
	while(T--)
	{
		memset(a,0,sizeof(a));
		cin>>s;
		for(auto i:s) a[i-'a']++;
		cin>>s;
		for(auto i:s) a[i-'a']--;
		bool ok=true;
		for(ll i=0;i<26;i++) if(a[i]%2!=0) ok=false;
		cout<<ok;
	}
}