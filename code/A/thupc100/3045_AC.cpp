#include <bits/stdc++.h>
using ll = long long;
#define N 1000010

using namespace std;
const ll mod = 998244353;





void solve(){

	string s,t;
	cin>>s>>t;

	vector<ll> Tong(26,0);
	for(char &ch:s) {
		Tong[ch-'a'] ^=1;
	}
	for(char &ch:t) {
		Tong[ch-'a'] ^=1;
	}

	for(ll &v:Tong) if(v) {
		cout<<"0";
		return ;
	}
	cout<<"1";

}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);

	int T=1;
	cin>>T;
	while(T--) solve();


	return 0;
}
/*






*/