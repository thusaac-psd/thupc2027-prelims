#include<bits/stdc++.h>
#define ll long long
using namespace std;
string a,b;
int cnt[26];
void solve(){
	cin>>a>>b;
	memset(cnt,0,sizeof cnt);
	for(int i=0;i<(int)a.length();i++){
		cnt[a[i]-'a']++;
	}
	for(int i=0;i<(int)b.length();i++){
		cnt[b[i]-'a']++;
	}
	for(int i=0;i<26;i++){
		if(cnt[i]%2){
			cout<<"0";
			return;
		}
	}
	cout<<"1";
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int tt;
	cin>>tt;
	while(tt--)solve();
	return 0;
}