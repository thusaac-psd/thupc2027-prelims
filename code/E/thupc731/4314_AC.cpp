#include<bits/stdc++.h>
using namespace std;
int T,n,m;
string s;
void solve(){
	cin>>n,m=(n+1)/2;
	cout<<m<<endl;
	cout<<1<<" "<<n/2<<endl;
	for(int i=m;i>=2;i--)cout<<i<<" "<<n-i+1<<endl;
	cin>>s;
	for(int i=1;i<m;i++)if(s[i]&1){
		cout<<(s[0]&1?m-i+1:n-m+i)<<endl;
		return;
	}
	cout<<(s[0]&1?1:n)<<endl;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
//	cin>>T;
	T=1;
	while(T--)solve();
	return 0;
}