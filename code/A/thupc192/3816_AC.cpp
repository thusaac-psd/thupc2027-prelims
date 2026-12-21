#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e6+10,M=1e11;
int n,m;

void prework(){
	string a,b;
	map<char,int>ma;
	cin>>a>>b;
	n=a.length(),m=b.length();
	if((n-m)&1){
		cout<<0;
		return;
	}
	for(int i=0;i<n;i++){
		ma[a[i]]++;
	}
	for(int i=0;i<m;i++){
		ma[b[i]]++;
	}
	for(int i=0;i<=25;i++){
		if(ma[(char)(i+'a')]&1){
			cout<<0;
			return;
		}
	}
	cout<<1;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	int T=1;
	cin>>T;
	while(T--){
		prework();
	}
	return 0;
}
 