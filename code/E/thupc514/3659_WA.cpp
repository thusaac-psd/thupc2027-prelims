#include<bits/stdc++.h>
#define int long long
using namespace std;
int n;
vector<pair<int,int> > v;
void solve(int l,int r){
	if(l==r) return;
	int m=(l+r)/2;
	v.push_back({l,m});
	solve(l,m);
	solve(m+1,r);
}
signed main(){
	cin>>n;
	cout<<n-1<<"\n";
	for(int i=1;i<n;i++){
		cout<<i<<" "<<i<<"\n";
	}
	cout.flush();
	for(int i=1;i<n;i++){
		char c;
		cin>>c;
		if(c=='1'){
			cout<<i;
			return 0;
		}
	}
	cout<<n;
//	solve(1,n);
//	cout<<v.size()<<"\n";
//	for(pair<int,int> p:v){
//		cout<<p.first<<" "<<p.second<<"\n";
//	}
	return 0;
}

