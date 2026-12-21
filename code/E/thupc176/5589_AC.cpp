#include <iostream>
#include <string>
using namespace std;
int n;
string s;
int main(){
	ios::sync_with_stdio(0);
	cin>>n;
	cout<<(n+1)/2<<'\n';
	for (int i=1;i<=(n+1)/2;++i){
		cout<<i<<' '<<i+(n+1)/2-1<<'\n';
	}
	cout.flush();
	cin>>s;
	bool f=0;int ans=0;
	for (int i=0;i<(n+1)/2;++i){
		if (s[i]=='1')ans+=1,f=1;
		else ans+=(1-f)*2;
	}
	cout<<ans<<'\n';
	cout.flush();
	return 0;
}