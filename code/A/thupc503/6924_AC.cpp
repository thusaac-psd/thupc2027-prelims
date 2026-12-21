#include<bits/stdc++.h>
#define int long long
using namespace std;
int T,a[30],b[30];
string s,t;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--){
		cin>>s>>t;
		for(int i=0;i<s.size();i++)
			a[s[i]-'a'+1]++;
		for(int i=0;i<t.size();i++)
			b[t[i]-'a'+1]++;
		int f=1;
		for(int i=1;i<=26;i++){
			if(a[i]%2!=b[i]%2){
				f=0;
				break;
			}
		}
		for(int i=1;i<=26;i++) a[i]=b[i]=0;
		if(f) cout<<1;
		else cout<<0;
	}
	return 0;
}