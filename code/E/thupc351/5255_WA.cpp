#include<bits/stdc++.h>
using namespace std;
#pragma GCC target("avx2")
#define ll long long

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	int n,m;
	cin>>n;
	while(1<<m<n) m++;
	vector<int>q;
	vector<pair<int,int>>out;
	for(int i=1;i<=m;i++){
		int st=-1;
		for(int j=1;j<=n;j++){
			bool in=(j-1)&(1<<(i-1));
			if(in&&st==-1) st=j;
			else if(!in&&st!=-1){
				out.emplace_back(st,j-1);
				q.emplace_back(i-1);
				st=-1;
			}
		}
		if(st!=-1) {
			out.emplace_back(st,n);
			q.emplace_back(i-1);
		};
	}
	cout<<q.size()<<endl;
	for(auto [l,r]:out){
		cout<<l<<" "<<r<<endl;
	}
	string ans;
	cin>>ans;
	int val=0;
	for(int i=0;i<q.size();i++){
		if(ans[i]=='1') val|=1<<q[i];
	}
	cout<<val+1<<endl;
	return 0;
}
