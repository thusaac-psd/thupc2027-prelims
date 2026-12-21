#include<bits/stdc++.h>
#define int long long
#define M 998244353
using namespace std;
const int N=200005;
int m;
string s,t;

map<int,int>a,b; 
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>m;
	while(m--){
		cin>>s>>t;
		int la=s.size();
		int lb=t.size();
		a.clear();
		b.clear();
		for(int i=0;i<la;i++){
			a[s[i]-'a']++;
			a[s[i]-'a']&=1;
		}
		for(int i=0;i<lb;i++){
			b[t[i]-'a']++;
			b[t[i]-'a']&=1;
		}
		bool f=1;
		for(int i=0;i<26;i++){
			if(a[i]!=b[i]){
				f=0;
				break;
			}
		}
		if(f)cout<<1;
		else cout<<0;
	}
	
	return 0;
}

// 10
//
//
//a
//aaa
// ab
// ba
//
//abc
//
//ac
// aa
// bb
//
//a
//
//b
// abc
// bca
//
//abac
//
//cbbb
// aabb
// ccdd
//
//ac
//
//df
// aaaa
// a