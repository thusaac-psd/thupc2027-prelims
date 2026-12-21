#include <bits/stdc++.h>
#define zls rp++
#define ll long long
#define pii pair<ll,int>
using namespace std;
const ll inf=2e18;
const ll md=998244353;
string a,b;
int n,m;
void work(){
	cin>>a>>b;
	n=a.size(),m=b.size();
	a=" "+a,b=" "+b;
	if((n&1)!=(m&1)||(n==1&&m==1&&a!=b)){
		cout<<0;
		return ;
	}
	cout<<1;
}
int main(){
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin>>T;
	while(T--)
		work();
	return 0;
}