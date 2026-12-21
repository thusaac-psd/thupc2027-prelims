#include<bits/stdc++.h>
using namespace std;
int n,m;
string s;
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>n;
	m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;++i) cout<<i<<" "<<i+m-1<<endl;
	cin>>s;
	int sum=0;
	for(int i=0;i<s.size();++i)sum+=(s[i]=='1');
	if(s[0]=='1')cout<<sum<<endl;
	else cout<<2*m-sum<<endl;
	return 0;
}