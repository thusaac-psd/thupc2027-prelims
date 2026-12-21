#include<bits/stdc++.h>
#define int long long
using namespace std;
signed main(){
	int n;cin>>n;
	if(n==2){
		cout<<1<<endl<<"1 1"<<endl;char c;cin>>c;return cout<<(c=='1'?1:2)<<endl,0;
	}
	int m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++)cout<<i<<" "<<n+i-m-1<<endl;
	string s;cin>>s,s=" "+s;vector<bool> c(n+1,0);bool flag=0;
	for(int i=1;i<=m;i++)c[i]=(s[i]=='1'),flag|=c[i];
	if(!flag)return cout<<n<<endl,0;
	if(c[1]){
		for(int i=2;i<=m;i++)if(!c[i])return cout<<i-1<<endl,0;
		return cout<<n/2<<endl,0;
	}
	else{
		for(int i=m-1;i>=1;i--)if(!c[i])return cout<<n+i-m<<endl,0;
	}
	return 0;
}