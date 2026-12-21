#include <bits/stdc++.h>
using namespace std;
const int N=100010;
int n;
char a[N];
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>n;
	int len=(n+1)/2;
	cout<<len<<'\n';
	for(int i=1;i<=len;i++) cout<<i<<' '<<i+len-1<<'\n';
	cout.flush();
	for(int i=1;i<=len;i++) cin>>a[i];
	bool mk=0;
	int ans=0;
	for(int i=1;i<=len;i++){
		if(mk&&a[i]=='0'){
			ans=i-1;
			break;
		}
		if(a[i]=='0') ans=i+len;
		if(a[i]=='1') mk=1,ans=max(ans,i);
	}
	cout<<ans;
	cout.flush();
	return 0;
}
