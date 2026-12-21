#include<iostream>
#include<cmath>
using namespace std;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n;
	cin>>n;
	while(n--){
		string s,t;
		cin>>s>>t;
		if(abs((int)(s.size()-t.size()))&1) {
			cout<<0;
			continue;

		} 
		int c[30]{},ans=1;
		for(auto i:s) c[i-'a']++;
		for(auto i:t) c[i-'a']++;
		for(int i=0;i<26;i++) if(c[i]&1) ans=0;
		cout<<ans;
	}
   
	return 0;
}