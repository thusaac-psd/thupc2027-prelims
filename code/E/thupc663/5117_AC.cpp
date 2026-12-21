#include<bits/stdc++.h>
#define int long long
using namespace std;
void solve(){
	int n;
	cin>>n;
	cout<<n/2+n%2<<'\n';
	int m=n-n%2;
	for(int i=2;i<=n/2;i++)
	cout<<i<<' '<<m-i+1<<endl;
	cout<<"1 "<<n/2<<endl;
	if(n%2)cout<<n<<' '<<n<<endl;
	string s;
	cin>>s;
	if(n%2&&s[n/2+n%2-1]=='1'){
		cout<<n<<endl;
		return;
	}
	for(int i=0;i+1<n/2;i++)
	if(s[i]=='0'){
		if(s[n/2-1]=='1')cout<<i+1<<endl;
		else cout<<m-i<<endl;
		return;
	}
	if(s[n/2-1]=='1')cout<<n/2<<endl;
	else cout<<n/2+1<<endl;
}
signed main(){
	//	freopen(".in","r",stdin);
	//	freopen(".out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int t=1;
	//	cin>>t;
	while(t--)solve();
	return 0;
}
/*

*/