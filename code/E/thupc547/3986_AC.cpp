#include <bits/stdc++.h>
using namespace std;
typedef unsigned uint;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
template<typename T>inline void chmin(T &a,T b){if(a>b)a=b;}
template<typename T>inline void chmax(T &a,T b){if(a<b)a=b;}
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
const int N=2e5+5,MOD=998244353;
int n;
int main(){
	cin>>n;
	vector<pii> seq;
	int m=(n+1)/2;
	for(int i=1;i<=m;i++){
		seq.push_back({i,i+m-1});
	}
	cout<<m<<'\n';
	for(pii p:seq) cout<<p.first<<' '<<p.second<<'\n';
	cout.flush();
	string s; cin>>s;
	if(s[0]=='1'){
		for(int i=0;i<m;i++){
			if(s[i]=='0'){
				cout<<i<<'\n';
				return 0;
			}
		}
		cout<<m<<'\n';
		return 0;
	}
	for(int i=m-1;i>=0;i--){
		if(s[i]=='0'){
			cout<<n-(m-i-1)+(n%2)<<'\n';
			return 0;
		}
	}
	return 0;
}
