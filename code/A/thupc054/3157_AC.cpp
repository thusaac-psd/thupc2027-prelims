#include <bits/stdc++.h>
#define FAST ios::sync_with_stdio(false);cin.tie(0);cout.tie(0)
using namespace std;
/*
by qqqaaazzz

Let's look for a sparkling daydream...
*/
string f(string a){
	int k[26];
	memset(k,0,sizeof(k));
	for(auto i : a)k[i-'a']++;
	string res;
	for(int i=0;i<26;i++)res+=(k[i]%2+'0');
	return res;
}
void solve(){
	string a,b;
	cin>>a>>b;
	cout<<(f(a)==f(b));
}

signed main()
{
	FAST;
	int t;
	cin>>t;
	while(t--)solve();
	return 0;
}

