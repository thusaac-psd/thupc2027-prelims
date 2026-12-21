#include<bits/stdc++.h>
using namespace std;
vector<array<int, 2>> ans;
void solve(int l, int r)
{
	if(l==r || l==r-1) return;
	int mid=(l+r)/2;
	if(mid-l+1&1) mid++;
	int mid1=(l+mid)/2, mid2=(mid+1+r)/2;
	ans.push_back({mid1+1, mid2});
	solve(l, mid);
	solve(mid+1, r);
}
bitset<100005> bj, now;
int main()
{
	int n;
	cin>>n;
	ans.push_back({1, n/2});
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