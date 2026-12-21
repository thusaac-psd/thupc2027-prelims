#include<bits/stdc++.h>
#define int long long
using namespace std;
int n;
signed main(){
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
	cin>>n;
	for(int i=1;i<=n;i++){
		string s,t;
		cin>>s>>t;
		int x[36]={},y[36]={};
		for(char c:s){
			x[c-'a']++;
		}
		for(char c:t){
			y[c-'a']++;
		}
		int flg=1;
		for(int i=0;i<=26;i++){
			if(x[i]%2!=y[i]%2) flg=0;
		}
		cout<<flg;
	}
	return 0;
}

