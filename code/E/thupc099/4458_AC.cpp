#include<bits/stdc++.h>
using namespace std;
#define int long long
int b[100005];
signed main(){
	int n;
	cin>>n;
	string a;
	if(n==1){
		cout<<0<<endl;
		cin>>a;
		cout<<1<<endl;
		return 0;
	}
	int m=(n+1)/2;
	cout<<m<<endl;
	for(int i = 1;i<=m;i++){
		cout<<i<<" "<<m+i-1<<endl;
	}
	cin>>a;
	int l=1,r=n;
	for(int i = 1;i<=m;i++){
		if(a[i-1]=='0')b[i]++,b[m+i]--;
		else{
			l=max(l,i);
			r=min(r,m+i-1);
		}
	}
	for(int i = 1;i<=n;i++)b[i]+=b[i-1];
	for(int i = l;i<=r;i++){
		if(b[i]==0){
			cout<<i<<endl;
			return 0;
		}
	}
	//cout<<l<<endl;
	return 0;
} 