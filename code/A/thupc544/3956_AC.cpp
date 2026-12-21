#include<iostream>
using namespace std;
int T;
int vis[30];
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0); 
	cin>>T;
	while(T--){
		string a,b;cin>>a>>b;
		for(int i=0;i<26;i++) vis[i]=0;
		for(int i=0;i<a.length();i++) vis[a[i]-'a']++;
		for(int i=0;i<b.length();i++) vis[b[i]-'a']++;
		int ans=1;
		for(int i=0;i<26;i++) ans&=(vis[i]%2==0);
		cout<<ans;
	}
	return 0;
} 