#include<bits/stdc++.h>
using namespace std;
using ll=long long;
string a;
string b;
int T;
int cta[1001];
int ctb[1001];
void sol(){
	cin>>a>>b;
	if(abs((int)a.size()-(int)b.size())&1){
		cout<<"0";
		return;
	}
	for(auto &c:cta){
		c=0;
	}
	for(auto &c:ctb){
		c=0;
	}
	for(auto c:a){
		cta[c]++;
	}
	for(auto c:b){
		ctb[c]++;
	}
	for(int i=0;i<=1000;i++){
		if(abs(cta[i]-ctb[i])&1){
			cout<<"0";
			return;
		}
	}
	cout<<"1";
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>T;
	while(T--){
		sol();
	}
	
	return 0;
}