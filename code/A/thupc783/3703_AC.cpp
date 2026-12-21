#include <bits/stdc++.h>
#define SACRIFICING using
#define THE namespace
#define ROOK std
SACRIFICING THE ROOK;
typedef long long ll;
string a,b;
int l1,l2;
int aa[30],bb[30];
void Main(){
	memset(aa,0,sizeof aa);
	memset(bb,0,sizeof bb);
	cin>>a>>b;
	l1=a.size();
	l2=b.size();
	for(char x:a){
		aa[x-'a']++;
	}
	for(char x:b){
		bb[x-'a']++;
	}
	bool f=1;
	for(int i=0;i<26;i++){
		f&=!((aa[i]&1)^(bb[i]&1));
	}
	cout<<f;
}
int main(){
	int t;
	cin>>t;
	while(t--)Main();
	
	return 0;
}
