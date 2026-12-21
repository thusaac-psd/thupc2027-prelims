#include<bits/stdc++.h>
using namespace std;
string s,t;
map<int,int> mp;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int T;
	cin>>T;
	while(T--){
		cin>>s>>t;
		mp.clear();
		for(int i=0;i<s.size();i++){
			mp[int(s[i])]++;
		}
		for(int i=0;i<t.size();i++){
			mp[int(t[i])]--;
		}
		int flag=1;
		for(auto u:mp){
			int k=u.second;
			if(abs(k)%2!=0){
				flag=0;
				break;
			}
		}
		cout<<flag;
	}	
} 