#include<bits/stdc++.h>
#define ll long long
#define pll pair<ll,ll>
using namespace std;
const ll N=3e5+5,mod=998244353;
ll n,m;
string s;
signed main(){
	ios::sync_with_stdio(0),cout.tie(0),cin.tie(0);
	// freopen("1.in","r",stdin);
	cin>>n;m=(n+1)/2;
	// freopen("2.out","w",stdout);
	cout<<m<<endl;
	for(int i=1;i<=m;i++){
		cout<<i<<" "<<i+m-1<<endl;
	}
	// freopen("1.out","w",stdout);
	cin>>s;s=" "+s;
	ll ans=m;
	if(n==2){
		if(s[1]=='1') cout<<1<<endl;
		else cout<<2<<endl;
	}else{
		if(s[1]=='1'){
			ans=m;
			for(int i=2;i<=m;i++){
				if(s[i]=='0'){
					ans=i-1;
					break;
				}
			}
		}else{
			ans=n;
			for(int i=1;i<=m;i++){
				if(s[i]=='1'){
					ans=i+m-1;
					break;
				}
			}
		}
		cout<<ans<<endl;
	} 
	return 0;
}
/*
每个位置至少对应一个编码，所以至少是 ceil(n/2)
*/