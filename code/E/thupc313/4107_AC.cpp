#include<bits/stdc++.h>
#define int long long
using namespace std;
void solve()
{
	int n;
	cin>>n;
	int m=(n+1)/2;
	cout<<m<<"\n";
	for(int i=1;i<=m;i++) cout<<i<<" "<<i+m-1<<"\n";
	cout.flush();
	string s;
	cin>>s;
	int fl=s[0]=='1',cnt=0;
	for(int i=0;i<n;i++) cnt+=s[i]=='1';
	cout<<(fl?cnt:2*m-cnt)<<"\n";
	return;
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t=1;
//	cin>>t;
	while(t--) solve();
	return 0;
}
