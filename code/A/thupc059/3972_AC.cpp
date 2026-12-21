#include<bits/stdc++.h>
using namespace std;
const int N=2e6+5;
string s,t;
int cs[128],ct[128];
void solve(){
	cin>>s>>t;
	for(int i='a';i<='z';i++)
		cs[i]=ct[i]=0;
	for(auto c:s)
		cs[c]++;
	for(auto c:t)
		ct[c]++;
	for(int i='a';i<='z';i++)
		if(abs(cs[i]-ct[i])%2==1)
			return cout<<0,void();
	cout<<1;
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0); 
	int T;
	cin>>T;
	while(T--)solve();
	return 0;
}