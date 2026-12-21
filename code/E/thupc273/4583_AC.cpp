#include<bits/stdc++.h>
using namespace std;
#define psb push_back
#define f(i,l,r) for(int i=l,R##R=r;i<=R##R;++i)
#define g(i,l,r) for(int i=l,R##R=r;i>=R##R;--i)
const int N=1e6+10;
int n,m,l,r;
char c;
void mian(){
	cin>>n; m=n+1>>1;
	cout<<m<<'\n';
	f(i,1,m) cout<<i<<' '<<i+m-1<<'\n';
	cout.flush();
	f(i,1,m){
		cin>>c;
		if(c=='1') r=i,l=(l?l:i);
	}
	if(!l) cout<<n;
	else if(r==m) cout<<l+m-1;
	else cout<<r;
	cout.flush();
}
signed main(){
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	int T=1; f(i,1,T) mian();
	return 0;
}