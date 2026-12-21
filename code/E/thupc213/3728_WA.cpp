#include<bits/stdc++.h>
using namespace std;
#define int long long
int n;
vector<pair<int,int> > v;
void solve(int l,int r){
	if(l==r) return;
	int mid=l+r>>1;
	if(r-l+1>=3) v.push_back({(l+mid+1)/2,(mid+1+r)/2});
	solve(l,mid),solve(mid+1,r);
	return;
}
signed main(){
	// freopen("A.in","r",stdin);
	// freopen("A.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n;
	v.push_back({1,(n+1)/2});
	solve(1,n);
	cout<<v.size()<<'\n';
	for(auto [l,r]:v) cout<<l<<' '<<r<<'\n';
	return 0;
}