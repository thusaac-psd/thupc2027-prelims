#include<bits/stdc++.h>
#define int long long
#define rep(i,a,b) for(int i(a);i<=(b);++i)
#define req(i,a,b) for(int i(a);i>=(b);--i)
using namespace std;
signed main(){
	int n;
	cin>>n;
	int len=n/2;
	cout<<(n+1)/2<<'\n';
	rep(i,1,n){
		cout<<i<<' '<<i+len-1<<'\n';
		if(i+len>=n) break;
	}
	cout<<flush;
	string res;
	cin>>res;
	int pos;
	if(count(res.begin(),res.end(),'0')==(n+1)/2) pos=n;
	else if(count(res.begin(),res.end(),'1')==(n+1)/2) pos=(n+1)/2;
	else if(res[0]=='1') pos=res.find('0');
	else pos=res.find('1')+n/2;
	cout<<pos<<endl;
	return 0;
}
