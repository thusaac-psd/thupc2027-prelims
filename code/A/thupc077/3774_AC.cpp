#include <bits/stdc++.h>
#define ll long long
using namespace std;
char s[1000001];
ll a[27],b[27],t,n; 
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin >>t;
	while(t--){
		cin >>(s+1);
		n=strlen(s+1);
		memset(a,0,sizeof(a));memset(b,0,sizeof(b));
		for(int i=1;i<=n;i++) a[s[i]-'a']^=1;
		cin >>(s+1);
		n=strlen(s+1);
		ll fp=0;
		for(int i=1;i<=n;i++) b[s[i]-'a']^=1;
		for(int i=0;i<26;i++){
			if(a[i]!=b[i]) fp=1;
		}
		if(fp) cout <<"0";
		else cout <<"1";
	}
	return 0;
}
