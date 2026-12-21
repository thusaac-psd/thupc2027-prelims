#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int c[30],d[30];
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin>>T;
	while(T--){
		string a,b;
		cin>>a>>b;
		memset(c,0,sizeof(c));
		memset(d,0,sizeof(d));
		for(char i:a)c[i-'a']^=1;
		for(char i:b)d[i-'a']^=1;
		int fl=1;
		for(int i=0;i<26;i++){
			if(c[i]^d[i])fl=0;
		}
		cout<<fl;
	}
	return 0;
}
/*
ab
ba

babb
baabab
baaa
ba

baba
bb
*/