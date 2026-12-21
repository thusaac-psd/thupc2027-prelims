#include <bits/stdc++.h>
#define zls rp++
#define ll long long
#define pii pair<ll,int>
using namespace std;
const ll inf=2e18;
const ll md=998244353;
string a,b;
int n,m,c[2][35];
void work(){
	memset(c,0,sizeof c);
	cin>>a>>b;
	n=a.size(),m=b.size();
	a=" "+a,b=" "+b;
	for(int i=1;i<=n;i++)
		c[0][a[i]-'a']++;
	for(int i=1;i<=m;i++)
		c[1][b[i]-'a']++;
	for(int i=0;i<26;i++){
		if((c[0][i]&1)!=(c[1][i]&1)){
			cout<<0;
			return ;
		}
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