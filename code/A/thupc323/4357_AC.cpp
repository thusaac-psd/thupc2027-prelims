#include<bits/stdc++.h>
#define int long long
using namespace std;
int x[30],y[30];
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int t;cin>>t;
	while(t--){
		string a,b;cin>>a>>b;bool flg=1;
		for(int i=0;i<26;i++)x[i]=y[i]=0;
		for(int i=0;i<a.size();i++)x[a[i]-'a']=((x[a[i]-'a']+1)%2);
		for(int i=0;i<b.size();i++)y[b[i]-'a']=((y[b[i]-'a']+1)%2);
		for(int i=0;i<26;i++)if(x[i]!=y[i]){cout<<0;flg=0;break;}
		if(flg)cout<<1;
	}
	return 0;
}