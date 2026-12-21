#include<bits/stdc++.h>
using namespace std;
#define int long long
int T;
string a,b;
int t1[30],t2[30];
vector<int> ans;
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--){
		cin>>a>>b;
		for(int i=0;i<a.size();++i) ++t1[a[i]-'a'];
		for(int i=0;i<b.size();++i) ++t2[b[i]-'a'];
		for(int i=0;i<=25;++i){
			if(t1[i]%2!=t2[i]%2){
				ans.push_back(0);
				break;
			}
			if(i==25) ans.push_back(1);
		}
		for(int i=0;i<a.size();++i) --t1[a[i]-'a'];
		for(int i=0;i<b.size();++i) --t2[b[i]-'a'];
	}
	for(int i:ans) cout<<i;
	return 0;
}