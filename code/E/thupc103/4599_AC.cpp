#include<bits/stdc++.h>
using namespace std;
int n;
string s;
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=2;i<=(n+1)/2;i++) cout<<i<<" "<<n-i+1<<endl;
	cout<<1<<" "<<(n+1)/2<<endl;
	cin>>s;
	int p=(n+1)/2;
	for(int i=0;i<s.size();i++) if(s[i]=='0') {p=i+1;break;}
	if(s.back()=='0') p=n-p+1;
	cout<<p<<endl;
	return 0;
}