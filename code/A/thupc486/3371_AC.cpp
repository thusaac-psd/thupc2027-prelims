#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pint;
string s;
int c[26];
signed main(){
	std::ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin >> T;
	while(T--){
		memset(c,0,sizeof(c));
		cin >> s;
		for(char x:s) c[x-'a']^=1;
		cin >> s;
		for(char x:s) c[x-'a']^=1;
		int s=0;
		for(int i=0;i<26;++i) s+=c[i];
		cout << (s?0:1);
	}
	return 0;
}