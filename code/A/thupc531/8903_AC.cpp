#include<bits/stdc++.h>
using namespace std;

int T,tot[2][30];
string s,t;

void clear(){
	memset(tot,0,sizeof(tot));
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>T;
	while (T--){
		cin>>s>>t;
		clear();
		for (auto i:s)  tot[0][i-'a']++;
		for (auto i:t)  tot[1][i-'a']++;
		bool ans=true;
		for (int i=0;i<26;i++){
			if (tot[0][i]%2!=tot[1][i]%2){
				ans=false;
				break;
			}
		}
		if (ans)  cout<<1;
		else  cout<<0;
	}
	return 0;
}