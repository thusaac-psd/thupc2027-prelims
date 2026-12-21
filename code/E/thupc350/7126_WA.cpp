#include<bits/stdc++.h>
using namespace std;
int n;
string a[200005];
signed main()
{
	cin>>n;
	if(n%2==0) n--;
	int ans=(n+1)/2;
	cout<<ans<<'\n';
	for(int i=1;i<=ans;i++) cout<<i<<' '<<i+ans-1<<'\n';
	return 0;
}