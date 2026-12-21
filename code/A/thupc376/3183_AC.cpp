#include<bits/stdc++.h>
#define int long long
using namespace std;
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int _T;cin>>_T;
	while(_T--){
		string a,b;cin>>a>>b;int c[26];memset(c,0,sizeof(c));
		for(char ch:a)c[ch-'a']++;
		for(char ch:b)c[ch-'a']--;
		bool flag=1;
		for(int i=0;i<26;i++)if(c[i]&1){flag=0;break;}
		cout<<flag;
	}
	return cout<<"\n",0;
}