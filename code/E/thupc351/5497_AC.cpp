#include<bits/stdc++.h>
using namespace std;
#define ll long long

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	int n,m;
	cin>>n;
	m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++){
		cout<<i<<" "<<i+m-1<<endl;
	} 
	string ans;
	cin>>ans;
	int ans1=0;
	for(int i=0;i<ans.size();i++){
		if(ans[i]=='1') ans1++;
	}
	if(ans[0]=='1'){
		cout<<ans1<<endl;
	}else{
		cout<<n-ans1+(n%2)<<endl;
	}
	return 0;
}
