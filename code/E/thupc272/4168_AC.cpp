#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N=1e5+7;
int n,m,ans[N];
signed main(){
	cin>>n;
	m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++) cout<<i<<" "<<i-m+n-1<<endl;
	char ch;
	int r=0,l=m+1;
	for(int i=1;i<=m;i++){
		cin>>ch;
		ans[i]=ch-'0';
		if(ans[i]) l=min(l,i),r=max(r,i);
	}
	if(l>m) cout<<n<<endl;
	else if(l==1) cout<<r<<endl;
	else cout<<l+n-m-1<<endl;
	return 0;
}
