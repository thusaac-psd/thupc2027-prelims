#include <bits/stdc++.h>
#define ll long long
#define fi first
#define sd second
#define pb push_back 
using namespace std;
const int N=1e6+10,M=1010;
int n,m,k,x,y,z,a[N],b[N],c[N],mp[33];
string s,t;
void solve() {
	for (int i=0;i<26;i++) mp[i]=0;
	cin>>s>>t;
	for (int i=0;i<s.size();i++) mp[s[i]-'a']++;
	for (int i=0;i<t.size();i++) mp[t[i]-'a']--;
	for (int i=0;i<26;i++)
	{
		if (mp[i]%2==1 || mp[i]%2==-1)
		{
			cout<<"0";
			return ;
		}
	}
	cout<<"1";
}
int main() {
	ios::sync_with_stdio(0),cin.tie(0);
	int t;
	cin>>t;
	while (t--) solve();
	return 0;
} 