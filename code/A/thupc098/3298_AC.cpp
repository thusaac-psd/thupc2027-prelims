#include<bits/stdc++.h>
using namespace std;
int cnts[30],cntt[30];
int main(){
	
	int T;
	cin>>T;
	while(T--){
		for(int i=1;i<=26;i++) cnts[i]=cntt[i]=0;
		string s,t;
		cin>>s>>t;
		int n=s.size(),m=t.size();
		if((n%2)!=(m%2)){
			cout<<"0";
			continue;
		}
		for(char ch:s) cnts[ch-'a'+1]++;
		for(char ch:t) cntt[ch-'a'+1]++;
		bool flag=true;
		for(int i=1;i<=26;i++){
			if((cnts[i]%2)!=(cntt[i]%2)) flag=false;
		}
		cout<<flag;
	}
}