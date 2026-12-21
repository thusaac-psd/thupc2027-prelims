#include<bits/stdc++.h>
using namespace std;
int T,n,m;
string a,b;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>T;
	while(T--){
		cin>>a>>b;
		n=a.size(),m=b.size();
		if((n&1)!=(m&1)){
			cout<<"0";
			continue;
		}
		int sa=0,sb=0;
		for(auto c:a)sa^=(1<<(c-'a'));
		for(auto c:b)sb^=(1<<(c-'a'));
		if(sa==sb)cout<<"1";
		else cout<<"0";
	}
	return 0;
}