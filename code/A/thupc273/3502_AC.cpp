#include<bits/stdc++.h>
using namespace std;
#define psb push_back
#define f(i,l,r) for(int i=l,R##R=r;i<=R##R;++i)
#define g(i,l,r) for(int i=l,R##R=r;i>=R##R;--i)
const int N=1e6+10;
int n,c1[N],c2[N];
string s,t;
void mian(){
	f(i,'a','z') c1[i]=c2[i]=0;
	cin>>s>>t;
	for(char c:s) ++c1[c];
	for(char c:t) ++c2[c];
	f(i,'a','z') if(c1[i]-c2[i]&1) return cout<<0,void();
	cout<<1;
}
signed main(){
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	ios::sync_with_stdio(0); cin.tie(0),cout.tie(0);
	int T=1; cin>>T; f(i,1,T) mian();
	return 0;
}