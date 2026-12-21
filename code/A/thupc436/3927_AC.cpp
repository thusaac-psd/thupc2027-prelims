#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int _;

vector<bool> ans;

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>_;
	while(_--){
		string a,b;
		cin>>a>>b;
		vector<int> cnta(26,0),cntb(26,0);
		bool flag=1;
		for(int i=0;i<(int)a.size();i++){
			cnta[a[i]-'a']++;
		}
		for(int i=0;i<(int)b.size();i++){
			cntb[b[i]-'a']++;
		}
		for(int i=0;i<26;i++){
			if((cnta[i]&1)!=(cntb[i]&1)){
				flag=0;
			}
		}
		ans.push_back(flag);
	}
	for(bool i:ans){
		cout<<i;
	}
	cout<<"\n";
	return 0;
}
/*
1101011100
*/