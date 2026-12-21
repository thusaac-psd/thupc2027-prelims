#include<bits/stdc++.h>
using namespace std;//T1好像是唐题 
int t;
string s[2];
int a[30][2];
inline void solve(){
	memset(a,0,sizeof(a));
	for(int l=0;l<=1;l++){
		for(int i=0;i<s[l].size();i++){
			if(i%2==0){
				a[s[l][i]-'a'][l]++;
			}
		}	
	}
	for(int i=0;i<=25;i++){
		if(a[i][0]!=a[i][1]){
			putchar('0');
			return;
		}
	}
	putchar('1');
}
int main(){
	cin>>t;
	while(t--){
		cin>>s[0]>>s[1];
		solve();
	}
	return 0;
}