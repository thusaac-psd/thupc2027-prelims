#include<bits/stdc++.h>
#define fo(i,a,b) for(int i(a);i<=(b);++i)
#define dfo(i,a,b) for(int i(a);i>=(b);--i)
#define int long long
using namespace std;
string a,b;
int bj[27];
inline void solve(){
	cin>>a>>b;
	fo(i,0,26)bj[i]=0;
	fo(i,0,(int)a.size()-1){
		bj[a[i]-'a']++;
	}
	fo(i,0,(int)b.size()-1){
		bj[b[i]-'a']++;
	}
	int ok=1;
	fo(i,0,25){
		if(bj[i]&1){
			ok=0;
		}
	}
	cout<<ok;
}
signed main(){
	ios::sync_with_stdio(false),cin.tie(nullptr);
	int T=1;
	cin>>T;
	while(T--)solve();
	return 0;
}