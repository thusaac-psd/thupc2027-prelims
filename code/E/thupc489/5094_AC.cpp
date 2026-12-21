#include<bits/stdc++.h>
using namespace std;
int main(void){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int n;cin>>n;
	int m=(n+1)>>1;
	cout<<m<<"\n";
	for(int i=1;i<=m;++i){
		int l=(i==1?1:2*i-2),r=(i==m?n-1:2*i);
		if(n==2&&l==1)r=1;
		cout<<l<<" "<<r<<"\n";
	}cout.flush();
	string s;cin>>s;
	int cnt=0,idx=0;
	for(int i=1;i<=m;++i){
		if(s[i-1]=='1'){cnt++;if(!idx)idx=i;}
	}
	int ans=0;
	if(!cnt)ans=n;
	else if(cnt==1){if(idx==1){ans=1;}else{ans=2*idx-1;}}
	else ans=2*idx;
	cout<<ans;cout.flush();return 0;
}