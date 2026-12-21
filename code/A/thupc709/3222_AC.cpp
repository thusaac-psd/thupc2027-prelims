#include <bits/stdc++.h>
using namespace std;
void solve(){
	string a,b;
	cin>>a>>b;
	vector<int> vc(26);
	for(char c:a){
		vc[c-'a']++;
	}
	for(char c:b){
		vc[c-'a']--;
	}
	for(int i=0;i<26;i++){
		if(vc[i]%2){
			cout<<0;
			return;
		}
	}
	cout<<1;
	return;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin>>T;
	while(T--)solve();
	return 0;
}