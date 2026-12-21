#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,m,p,l,r;string a;
signed main(){
	ios::sync_with_stdio(0);
	cin>>n,m=(n+1)/2;
	cout<<m<<'\n';
	for(int i=1;i<=m;i++)
		cout<<i+1<<' '<<min(m+i,n)<<'\n';
	cout.flush(),cin>>a,l=-1;
	for(int i=0;i<m;i++){
		if(a[i]=='1'){
			if(l==-1)l=i+1;
			r=i+1;
		}
	}
	if(l==-1)p=1;
	else if(l==1)p=r+1;
	else p=l+m;
	cout<<p<<'\n',cout.flush();
	return 0;
}