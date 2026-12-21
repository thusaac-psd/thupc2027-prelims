#include<bits/stdc++.h>
#define int long long
using namespace std;
int t,c1[26],c2[26];
string a,b;
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>t;
	while(t--){
		cin>>a>>b,memset(c1,0,sizeof c1),memset(c2,0,sizeof c2);
		for(char c:a)c1[c-'a']++;for(char c:b)c2[c-'a']++;
		int flag=1;for(int i=0;i<26;i++)flag&=(c1[i]&1)==(c2[i]&1);cout<<flag;
	}
}