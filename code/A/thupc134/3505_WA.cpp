#include<bits/stdc++.h>
using namespace std;
#define int long long
int t;
string a,b;
int ca[300],cb[30];
signed main(){
	ios::sync_with_stdio(false);cin.tie(0),cout.tie(0);
	cin>>t;
	while(t--){
		cin>>a>>b;
		for(auto x:a)ca[x-'a']++;
		for(auto x:b)cb[x-'a']++;
		bool flag=1;
		for(int i=0;i<26;i++){
			if((ca[i]-cb[i])%2==1)flag=0;
		}
		for(auto x:a)ca[x-'a']--;
		for(auto x:b)cb[x-'a']--; 
		if(flag)cout<<1;
		else cout<<0;
	}
	return 0;
}