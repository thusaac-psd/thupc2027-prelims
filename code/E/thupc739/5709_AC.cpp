#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5+5;
int n,h[N],v[N],cnt;mt19937 rnd(time(0));
void add(int l,int r){
	cnt++;
	cout<<l<<" "<<r<<endl;fflush(stdout);h[l]+=v[cnt];h[r+1]-=v[cnt];
}
signed main(){
	cin>>n;
	cout<<(n+1)/2<<endl;fflush(stdout);
	for(int i=1;i<=n;i++) v[i]=rnd();
	if(n&1){
		add(1,1);
		for(int i=1;i<n-3;i+=2) add(i,i+2);
		add(n-2,n-1);
	}else if(n!=2){
		add(1,2);
		for(int i=2;i<n-3;i+=2) add(i,i+2);
		add(n-2,n-1);
	}else add(1,1);int res=0;
	for(int i=1;i<=cnt;i++){
		char x;cin>>x;
		if(x=='1') res+=v[i];
	}
	for(int i=1;i<=n;i++){
		h[i]+=h[i-1];
		if(h[i]==res){cout<<i;fflush(stdout);}
	}
	return 0;
}