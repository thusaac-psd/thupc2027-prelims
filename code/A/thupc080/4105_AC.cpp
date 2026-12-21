#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using pii=pair<int,int>;
#define fi first
#define se second
#define mp make_pair
#define debug1(x) cerr<<(#x)<<"="<<(x)<<" "
#define debug2(x) cerr<<(#x)<<"="<<(x)<<"\n"
template<class T>
inline void operator += (vector<T>&a,const T &b){a.emplace_back(b);}
namespace ARIS2_0{
	bitset<26>cnt;
	void solve(){
		string a,b;cin>>a>>b;
		cnt=0;
		for(char c:a)cnt[c-'a']=cnt[c-'a']^1;
		for(char c:b)cnt[c-'a']=cnt[c-'a']^1;
		for(int i=0;i<26;i++){
			if(cnt[i]){
				cout<<"0";
				return;
			}
		}
		cout<<"1";
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T=1;cin>>T;
	while(T--)ARIS2_0::solve();
	cout<<"\n";
	return 0;
}
/*
g++ -std=c++14 -Wall -Wextra -Wshadow -Wconversion
*/