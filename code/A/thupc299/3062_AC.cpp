#include<bits/stdc++.h>
#define IOS ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
using namespace std;
int T;
string A,B,ans="";
signed main(){
	IOS
	cin>>T;
	while(T--){
		cin>>A>>B;
		int m1=0,m2=0;
		for(char c:A)m1^=1<<(c-'a');
		for(char c:B)m2^=1<<(c-'a');
		ans+=(m1==m2?'1':'0');
	}
	cout<<ans<<"\n";
	return 0;
}