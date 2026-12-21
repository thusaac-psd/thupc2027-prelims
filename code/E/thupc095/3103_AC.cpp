#if 0
g++ -std=c++14 -pipe -Wall -Wextra $0 $* -o ${0%.*} && ./${0%.*}
exit
#endif
#include<bits/stdc++.h>
#define i64 int64_t
using namespace std;
#define deb(a...) [](auto...b){char s[]=" , ,"#a;strtok(s,",");((cerr<<strtok(0,",")<<"="<<b<<"; "),...)<<endl;}(__LINE__,a)

const int maxn=1e5+10;
int n,ad[maxn];

signed main(){
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>n;
	cout<<((n+1)/2)<<'\n';
	for(int i=1;i<=(n+1)/2;++i){
		cout<<i<<' '<<i+n/2-1<<'\n';
	}cout<<flush;
	string s;cin>>s;s=' '+s;
	for(int i=1;i<=(n+1)/2;++i){
		int l=i,r=i+n/2-1;
		if(s[i]=='1')++ad[l],--ad[r+1];
		else ++ad[1],--ad[l],++ad[r+1];
	}
	for(int i=1;i<=n;++i)ad[i]+=ad[i-1];
	for(int i=1;i<=n;++i)if(ad[i]==(n+1)/2)cout<<i,exit(0);
}
