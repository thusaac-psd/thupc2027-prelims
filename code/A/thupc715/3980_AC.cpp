#include<bits/stdc++.h>

#define fi first
#define se second

using namespace std;
using ll=long long;

constexpr int N=2e5+10;
constexpr ll MOD=998244353;

void solve(){
	string s,ss; cin>>s>>ss;
	map<char,int> sq,ssq;
	for(auto e:s)
		sq[e]++;
	for(auto &e:sq)
		e.se=e.se&1;
	for(auto e:ss)
		ssq[e]++;
	for(auto &e:ssq)
		e.se=e.se&1;
	for(auto e:sq)
		ssq[e.fi]-=e.se;
	for(auto e:ssq){
		if(e.se!=0){
			cout<<"0";
			return;
		}
	}
	cout<<"1";
}

int main(){
	cin.tie(0);
	
	int T; cin>>T;
	while(T--)solve();
	
	return 0;
}