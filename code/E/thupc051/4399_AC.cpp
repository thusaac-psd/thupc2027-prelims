#include<bits/stdc++.h>
using namespace std;
int main(){
//	ios::sync_with_stdio(false);
//	cin.tie(0);
//	cout.tie(0);
	int n;
	cin>>n;
	int m=(n+1)/2;
	cout<<m<<'\n';
	for (int i=1;i<=m;i++) cout<<i<<' '<<min(n,i+m-1)<<'\n';
	cout<<endl;
	string s;
	cin>>s;
	int cnt=0;
	for (int i=0;i<s.length();i++) if (s[i]=='1')cnt++;
	if (s[0]=='1') cout<<cnt<<endl;
	else cout<<2*m-cnt<<endl; 
	return 0;
}	