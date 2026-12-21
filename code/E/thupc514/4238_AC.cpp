#include<bits/stdc++.h>
#define int long long
using namespace std;
int n;
signed main(){
	cin>>n;
	cout<<(n+1)/2<<"\n";
	cout<<1<<" "<<n/2<<"\n";
	for(int i=1;i<(n+1)/2;i++){
		cout<<i+1<<" "<<n-i<<"\n";
	}
	cout.flush();
	char x;
	cin>>x;
	int u=x-'0';
	for(int i=2;i<=(n+1)/2;i++){
		cin>>x;
		if(x=='1') continue;
		int v=i-1;
		if(u) cout<<v;
		else cout<<n-v+1;
		return 0;
	}
	int v=(n+1)/2;
	if(u) cout<<v;
	else cout<<n-v+1;
	return 0;
}

