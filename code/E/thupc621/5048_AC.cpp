#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+5;
int n,m;
string s;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>n;
	m=(n+1)/2;
	cout<<m<<'\n';
	cout.flush();
	for(int l=2,r=n/2+1;r<=n;l++,r++){
		if(n%2&&r==n)l=n;
		cout<<l<<' '<<r<<'\n';
		cout.flush();
	}
	cin>>s;
	s=" "+s;
	int l=1,r=0;
	for(int i=2;i<=m;i++){
		if(s[i-1]=='0'&&s[i]=='1')l=i;
		if(s[i-1]=='1'&&s[i]=='0')r=i-1;
	}
	if(s[m]=='1')r=m;
	if(n%2&&l==m)l--;
	cout<<l+r<<'\n';
	cout.flush();
}
