#include<bits/stdc++.h>
#define int long long
#define x first
#define y second
using namespace std;
const int N=2e6+10,mod=998244353;
typedef pair<int,int> pii;
typedef long long ll;
/*

*/
int C,T=1;
string s,t;
void Lain(){
	cin>>s>>t;
	for(char i='a';i<='z';i++){
		int cnt=0;
		for(char ch:s) if(ch==i) ++cnt;
		for(char ch:t) if(ch==i) --cnt;
		if(cnt&1) return cout<<0,void();
	} cout<<1;
	return;
}
signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	cin>>T; while(T--) Lain();
	return 0;
}


