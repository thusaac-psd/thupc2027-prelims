#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e6;
int T,cs[200],ct[200];
string s,t;
int main(void) {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--) {
		cin>>s>>t;
		int n=s.size(),m=t.size();
		if((n&1)!=(m&1)) {
			cout<<0;
			continue;
		}
		for(int i='a'; i<='z'; i++) {
			cs[i]=0;
			ct[i]=0;
		}
		for(int i=0; i<n; i++) {
			++cs[s[i]];
		}
		for(int i=0; i<m; i++) {
			++ct[t[i]];
		}
		bool f=true;
		for(int i='a'; i<='z'; i++) {
			int t=abs(cs[i]-ct[i]);
			if(t&1) {
				f=false;
				break;
			}
		}
		cout<<f;
	}
	return 0;
}