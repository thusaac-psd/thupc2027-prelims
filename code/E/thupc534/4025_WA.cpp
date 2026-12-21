#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=1e6+5,mod=998244353; 
int n,l,r;
string s;
signed main(){
//	ios::sync_with_stdio(0);
//	cin.tie(0),cout.tie(0); 
	cin>>n;
	int w=(n+1)/2;
	cout<<w<<'\n';
	for(int i=1;i<=w;i++) cout<<i<<' '<<i+w-1<<'\n';
	cin>>s;
	s=' '+s;
	if(s[1]=='1'){
		int ans=1;
		for(int i=2;i<=w;i++)
			if(s[i]=='0'){ans=i-1; break;}
		cout<<ans<<'\n';
	} 
	else{
		int ans=n;
		for(int i=2;i<=w;i++)
			if(s[i]=='1'){ans=i+w-1; break;}
		cout<<ans<<'\n';
	}
	
} 