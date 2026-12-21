#include<bits/stdc++.h>
using namespace std;
string a,b;
int x[35],y[35];
int l,r;
stack<char> s;
void sl(){
	cin>>a>>b;
	for(int i=1;i<=26;i++){
		x[i]=y[i]=0;
	}
	for(int i=0;i<a.size();i++){
		x[a[i]-'a'+1]++;
	}
	for(int i=0;i<b.size();i++){
		y[b[i]-'a'+1]++;
	}
	for(int i=1;i<=26;i++){
		x[i]%=2;
		y[i]%=2;
		if(x[i]!=y[i]){
			cout<<0;
			return ;
		}
	}
	cout<<1;
	return ;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0); 
	int t;
	cin>>t;
	while(t--){
		sl();
	}
	return 0;
}