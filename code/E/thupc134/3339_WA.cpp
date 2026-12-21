#include<bits/stdc++.h>
using namespace std;
int n;
string s;
int main(){
	cin>>n;
	cout<<n-1<<endl;
	for(int i=2;i<=n;i++) cout<<i<<' '<<n<<endl;
	cin>>s;
	int ans=1;
	for(int i=0;i<s.size();i++) ans+=(s[i]=='1');
	cout<<ans<<endl;
	return 0;
}