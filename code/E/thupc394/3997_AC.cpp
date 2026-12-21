#include<bits/stdc++.h>
#define int long long
#define N 100005
#define mod 1000000007
#define B 13331
#define pii pair<int,int>
#define x first
#define y second
#define pct __builtin_popcount
#define mpi make_pair
#define inf 1e9
#define eps 1e-10
using namespace std;
int Tc=1,n;
void solve(int cs){
	if(!cs)return;
	cin>>n;
	cout<<(n+1)/2<<'\n';
	for(int i=2,j=n-1;i<=(n+1)/2;i++,j--){
		cout<<i<<' '<<j<<'\n';
	}
	cout<<"1 "<<(n+1)/2<<'\n';
	int pos=1;
	for(int i=1;i<(n+1)/2;i++){
		char c;
		cin>>c;
		if(c=='1')pos++;
	}
	char c;
	cin>>c;
	if(c=='0')pos=n-pos+1;
	cout<<pos<<'\n';
}
signed main(){
	// ios::sync_with_stdio(0);
	// cin.tie(0);cout.tie(0);
	// init();
	// cin>>Tc;
	for(int cs=1;cs<=Tc;cs++){
		solve(cs);
	}
	// cerr<<clock()*1.0/CLOCKS_PER_SEC<<'\n';
	return 0;
}