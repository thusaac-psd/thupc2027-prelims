#include<bits/stdc++.h>
using namespace std;
#define MAXN 100010
int n;
int main(){
	cin>>n;
	cout<<(n+1)/2<<endl;
	cout<<1<<" "<<n/2<<endl;
	for(int i=2;i<=(n+1)/2;++i) cout<<i<<" "<<n-i+1<<endl;
	string s;
	cin>>s;
	if(s.length()==1){
		if(s[0]=='1') cout<<1<<endl;
		else cout<<2<<endl;
		return 0;
	}int tmp=s.find('0',1);
	if(tmp==string::npos){
		if(s[0]=='1') cout<<(n+1)/2<<endl;
		else cout<<n-(n+1)/2+1<<endl;
	}else{
		if(s[0]=='1') cout<<tmp<<endl;
		else cout<<n+1-tmp<<endl;
	}
	return 0;
}