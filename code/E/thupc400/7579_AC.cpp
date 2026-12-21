#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int N=1e5+5;
int n,m,ans[N];
signed main(){
	cin.tie(0)->sync_with_stdio(false);
	cin>>n;
	if(n==2)
	{
		cout<<1<<endl;
		cout<<1<<" "<<1<<endl;
		cout.flush();
		int x;cin>>x;
		if(x==1) cout<<"1";
		else cout<<"2";
		cout.flush();
		return 0;
	}
	cout<<(n+1)/2<<endl;
	cout<<1<<' '<<n/2<<endl;
	cout<<(n-1)/2+1<<' '<<n-1<<endl;
	//3 : 1 2,2 2
	for(int i=3;i<=(n+1)/2;++i)
	cout<<1+i-2<<' '<<n-1-(i-2)<<endl;
	cout.flush();
	for(int i=1;i<=(n+1)/2;++i)
	{
		char c;cin>>c;
		ans[i]=c-'0';
	}
	if(ans[1] && ans[2])
	{
		cout<<(n-1)/2+1;
		cout.flush();
		return 0;
	}
	if(!ans[1] && !ans[2])
	{
		cout<<n;
		cout.flush();
		return 0;
	}
	for(int i=3;i<=(n+1)/2;++i)
	{
		if(ans[i]) continue;
		cout<<(ans[1]?i-2:n-(i-2));
		cout.flush();
		return 0;
	}
	cout<<(ans[1]?1+(n+1)/2-2:n-1-((n+1)/2-2));
	cout.flush();
	return 0;
}