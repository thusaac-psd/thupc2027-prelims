#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll n,m;
ll tt[26];
string s,t; 
int main(){
//	freopen("test1.in","r",stdin);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	ll ti;cin>>ti;while(ti--){
		cin>>s>>t;n=s.length();m=t.length();
//		cout<<n<<' '<<m<<'\n';
		for(int i=0;i<26;i++)tt[i]=0;
		for(int i=0;i<n;i++)tt[s[i]-'a']++;
		for(int i=0;i<m;i++)tt[t[i]-'a']++;
		ll kz=0;
		for(int i=0;i<26;i++)if(tt[i]%2==1)kz=1; 
		cout<<(kz^1); 
	}return 0;
}
