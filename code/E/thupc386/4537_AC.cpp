#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+10;
int n;
string s;
void solve(){
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++){
		cout<<i<<" "<<i+(n+1)/2-1<<endl;
	}
	cin>>s;
	s=" "+s;
	int l=1,r=n;
	for(int i=1;i<=(n+1)/2;i++){
		if(s[i]=='1'){
			l=max(l,i);
			r=min(r,i+(n+1)/2-1);
		}else{
			if(i<=l)l=max(i+(n+1)/2,l);
			if(i+(n+1)/2-1>=r)r=min(r,i-1);
		}
	}
	cout<<l<<endl;
}
signed main(){
	solve();
	return 0;
}