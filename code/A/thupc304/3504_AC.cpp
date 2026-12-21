#include<bits/stdc++.h>
using namespace std;
int t,cnta[26],cntb[26];
string a,b;
void solve()
{
	memset(cnta,0,sizeof cnta);
	memset(cntb,0,sizeof cntb);
	cin>>a>>b;
	for(int i=0;i<a.size();i++) cnta[a[i]-'a']^=1;
	for(int i=0;i<b.size();i++) cntb[b[i]-'a']^=1;
	for(int i=0;i<26;i++) if(cnta[i]!=cntb[i]) return cout<<0,void();
	cout<<1;
}
int main()
{
	cin>>t;
	while(t--) solve();
	return 0;
}