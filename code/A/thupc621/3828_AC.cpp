#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)

using namespace std;
const int N=2e5+5;
string a,b;
int s1[26+5],s2[26+5];

void solve(){
	cin>>a>>b;
	a='0'+a;b='0'+b;
	int l1=a.length()-1,l2=b.length()-1;
	memset(s1,0,sizeof(s1));
	memset(s2,0,sizeof(s2));
	rep(i,1,l1)s1[a[i]-'a']++;
	rep(i,1,l2)s2[b[i]-'a']++;
	rep(i,0,26)
		if(s1[i]%2!=s2[i]%2){
			cout<<0;
			return;
		}
	cout<<1;
}
signed main(){
	std::cin.tie(nullptr);std::cout.tie(nullptr);
	ios::sync_with_stdio(false);
	int TEST=1;
	cin>>TEST;
	while(TEST--)
		solve();
	return 0;
}