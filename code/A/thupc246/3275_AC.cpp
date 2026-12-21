#include<bits/stdc++.h>
using namespace std;
string a,b;
int ct[40]; 
void work(){
	cin>>a>>b;
	for(int i=0;i<26;i++){
		ct[i]=0; 
	}
	for(char c:a){
		ct[c-'a']^=1;
	}
	for(char c:b){
		ct[c-'a']^=1;
	}
	for(int i=0;i<26;i++){
		if(ct[i]!=0){
			cout<<"0";
			return;
		} 
	}
	cout<<"1"; 
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t=1;
	cin>>t;
	while(t--){
		work();
	}
}