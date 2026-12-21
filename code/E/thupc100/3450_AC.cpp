#include <bits/stdc++.h>
using ll = long long;
#define N 1000010

using namespace std;
const ll mod = 998244353;





void solve(){

	ll n;
	cin>>n;

	if(n%2==0) {
		ll m=n/2;
		ll l=1,r=n/2;
		cout<<m<<endl;
		for(ll i=1;i<=m;i++) {
			cout<<l<<" "<<r<<endl;
			l++;r++;
		}

		string s;
		cin>>s;

		ll ans;
		if(s[0]=='1') {
			ans=1;
			for(ll i=1;i<s.size();i++) {
				if(s[i]=='1') ans++;
				else break;
			}
		}
		else if(s[m-1]=='1') {
			ans=n-1;
			for(ll i=m-2;i>=0;i--) {
				if(s[i]=='1') ans--;
				else break;
			}
		}
		else ans=n;

		cout<<ans<<endl;
		

	}
	else {

		ll m=n/2+1;
		ll l=1,r=n/2+1;
		cout<<m<<endl;
		for(ll i=1;i<=m;i++) {
			cout<<l<<" "<<r<<endl;
			l++;r++;
		}
		string s;
		cin>>s;

		ll ans;
		if(s[0]=='1') {
			ans=1;
			for(ll i=1;i<s.size();i++) {
				if(s[i]=='1') ans++;
				else break;
			}
		}
		else if(s[m-1]=='1') {
			ans=n;
			for(ll i=m-2;i>=0;i--) {
				if(s[i]=='1') ans--;
				else break;
			}
		}
		// else ans=n;

		cout<<ans<<endl;


	}

}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);

	int T=1;
	// cin>>T;
	while(T--) solve();


	return 0;
}
/*






*/