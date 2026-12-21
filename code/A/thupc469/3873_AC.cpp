#include<bits/stdc++.h>
using namespace std;
string s,t;
int tong[100];
void solve(){
	cin>>s>>t;
	memset(tong,0,sizeof tong);
	for(auto c:s){
		tong[c-'a']^=1;
	}
	for(auto c:t){
		tong[c-'a']^=1;
	}
	int res=0;
	for(int i=0;i<=25;i++){
		res|=(tong[i]);
	}
	cout<<!res;
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int cid,T;
	cin>>T;
	while(T--){solve();}
}