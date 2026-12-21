#include<bits/stdc++.h>
using namespace std;
#define int long long

int read(){
	int s=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		s=s*10+c-'0';
		c=getchar();
	}
	return s*f;
}

int n,m;

signed main(){
	cin>>n;m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++)
		cout<<i<<' '<<i+m-1<<endl; 
	string s;cin>>s;int ans=0;
	for(int i=0;i<m;i++)
		if(s[i]=='1')ans++;
	if(s[0]=='1')cout<<ans<<endl;
	else cout<<2*m-ans<<endl;
	
	
	return 0;
}