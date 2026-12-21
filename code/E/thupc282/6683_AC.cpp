#include<bits/stdc++.h>
using namespace std;
const int N=2000005;
#define pb emplace_back
int n,a[N],ans;
string s;
inline void Main(){
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++){
		cout<<i<<" "<<i+(n+1)/2-1<<endl;
	}
	cin>>s;int l=1,r=n;
	for(int i=1;i<=(n+1)/2;i++){
		if(s[i-1]=='1'){
			l=max(l,i);r=min(r,i+(n+1)/2-1);
		}else{
			if(r>i+(n+1)/2-1)l=i+(n+1)/2;
			else r=i-1;
		}
	}
	cout<<l;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int T=1;
	while(T--)Main();
	return 0;
}