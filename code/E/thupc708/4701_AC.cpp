#include<bits/stdc++.h>
#define fo(i,a,b) for(int i(a);i<=(b);++i)
#define dfo(i,a,b) for(int i(a);i>=(b);--i)
#define int long long
using namespace std;
int n,m;
string s;
inline void solve(){
	cin>>n;
	m=(n+1)/2;
	cout<<m<<endl;
	fo(i,1,m)cout<<i+1<<' '<<min(n,m+i)<<endl;
	cin>>s;
	int p=1;
	if(s[0]=='1'){
		int cnt=0;
		for(char c:s)cnt+=(c=='1');
		p=cnt+1;
	}
	else{
		fo(i,0,m-1)
			if(s[i]=='1'){
				p=m+i+1;
				break;
			}
	}
	cout<<p<<endl;
}
signed main(){
	ios::sync_with_stdio(false),cin.tie(nullptr);
	int T=1;
//	cin>>T;
	while(T--)solve();
	return 0;
}