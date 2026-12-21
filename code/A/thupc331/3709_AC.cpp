#include<bits/stdc++.h>
#define ll long long
#define int long long
#define fir first
#define sec second
#define isz(v) (int)(v.size())
using namespace std;

const int maxn=1000005;
const int inf=0x3f3f3f3f3f3f3f3f;

namespace Solve {
	int a[maxn];
	void clear() {
		
	}
	auto solve(string s) {
		int n=isz(s),ex=0;
		for(int i=1;i<=n;i++) {
			a[i]=s[i-1];
		}
		vector<int> st;
		for(int i=1;i<=n;i++) {
			if(st.size()>=2&&a[st[isz(st)-1]]-a[st[isz(st)-2]]==a[st[isz(st)-1]]-a[i]) {
				int v=st[isz(st)-2];
				st.pop_back();
				st.pop_back();
				st.push_back(v);
			} else {
				st.push_back(i);
			}
		}
		vector<int> ans;
		for(int x:st) {
			ans.push_back(a[x]);
		}
		return ans; 
	}
	void main(int tid) {
		string s,t;
		cin>>s>>t;
		int n=isz(s),m=isz(t);
		fill(a+'a',a+'z'+1,0);
		for(char c:s) {
			a[c]++;
		}
		for(char c:t) {
			a[c]--;
		}
		int f=1;
		for(int i='a';i<='z';i++) {
			if(a[i]%2) {
				f=0;
			}
		}
		cout<<f;
	}
	void init() {
		
	}
}

signed main() {
//	freopen("data.in","r",stdin);
//	freopen("data.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int T=1;
	cin>>T;
	Solve::init();
	for(int t=1;t<=T;t++) {
		Solve::main(t);
		Solve::clear();
	}
#ifndef ONLINE_JUDGE
	cerr<<"Time: "<<clock()<<"ms\n";
#endif
}