#include<bits/stdc++.h>
#define int long long
#define mem(a) memset(a,0,sizeof(a))

using namespace std;

const int N=2e6+5;

long long n;
string s;

signed main(){
	cin>>n;
	cout<<(n+1)/2<<"\n";
	for(int i=1;i<=(n+1)/2;i++) cout<<i<<" "<<(n-1)/2+i<<endl;
	cin>>s;
	s=" "+s;
	if(s[1]=='1'){
		int d=1;
		while(d<(n+1)/2&&s[d+1]=='1') d++;
		cout<<d;
	}
	else{
		int d=1;
		while(d<(n+1)/2&&s[d+1]=='0') d++;
		if(n&1) cout<<d+(n+1)/2;
		else cout<<d+n/2<<"\n";
	}
}
