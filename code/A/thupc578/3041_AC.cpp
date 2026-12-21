#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;
typedef unsigned int uint;
typedef unsigned long long ull;
const ll mod=998244353;
string a,b;
int c[26];
void solve(){
	cin>>a>>b;
	memset(c,0,sizeof(c));
	for(auto x:a) c[x-'a']^=1;
	for(auto x:b) c[x-'a']^=1;
	for(int i=0;i<26;i++) if(c[i]){cout<<"0";return;}
	cout<<"1";
}
int main(){
	// freopen("test.in","r",stdin);
	// freopen("test.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int Ca=1;
	cin>>Ca;
	while(Ca--)solve();
	return 0;
}