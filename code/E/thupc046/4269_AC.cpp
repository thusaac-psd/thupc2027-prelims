#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0); 
	int n; cin>>n;
	cout<<(n+1)/2<<endl;
	int len=(n+1)/2;
	for (int i=1; i<=len; i++){
		cout<<i<<" "<<i+len-1<<endl;
	}
	string s; cin>>s;
	int mx=0,mn=n+10;
	for (int i=1; i<=len; i++){
		if (s[i-1]=='1'){
			mx=max(mx,i);
			mn=min(mn,i);
		}
	}
	if (mx==0) mx=mn=len+1;
	if (mn==1){
		cout<<mx;
	}
	else{
		cout<<mn+len-1;
	}
	cout<<endl;
}