#include<bits/stdc++.h>
using namespace std;
vector<array<int, 2>> ans;
int solve(int l, int r)
{
	if(l==r || l==r-1) return l;
	int mid=(l+r)/2;
	if(mid-l+1&1) mid++;
	int mid1=solve(l, mid);
	int mid2=solve(mid+1, r);
	ans.push_back({mid1+1, mid2});
	return mid;
}
bitset<100005> bj, now;
int main()
{
	int n;
	cin>>n;
	if(n==2)
	{
		cout<<1<<endl;
		cout<<1<<' '<<1<<endl;
		string s;
		cin>>s;
		if(s[0]=='1') cout<<1<<endl;
		else cout<<2<<endl;
		return 0;
	}
	int mid=(1+n)/2;
	if(mid&1) mid++;
	ans.push_back({1, mid});
	solve(1, n);
	cout<<ans.size()<<endl;
	for(auto [l, r] : ans) cout<<l<<' '<<r<<endl;
	string s;
	cin>>s;
	bj.set();
	bj[0]=0;
	for(int i=0; i<ans.size(); i++)
	{
		auto [l, r]=ans[i];
		now.set();
		now=(now>>l)<<l;
		now=(now<<100005-1-r)>>100005-1-r;
		if(s[i]=='0') now.flip();
		bj&=now;
	}
	cout<<bj._Find_first()<<endl;
}