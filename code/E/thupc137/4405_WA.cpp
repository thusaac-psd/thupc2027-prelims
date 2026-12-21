#include<bits/stdc++.h>
using namespace std;

#define int long long
#define pb emplace_back
const int M=1e5+5;
int n; char s[M];
bitset<M>vis;
vector<pair<int,int>>qry;
inline void OIer_WiFi(){
	scanf("%lld",&n);
	int mid=n>>1,m=mid<<1;
	for(int i=1;i<=mid;++i) qry.pb(i,mid+i-1);
	if(n&1) qry.pb(n,n);
	printf("%zu\n",qry.size());
	for(auto [L,R]:qry) printf("%lld %lld\n",L,R);
	fflush(stdout);
	scanf("%s",s+1);
	if((n&1)&&s[mid+1]=='1'){
		printf("%lld\n",n);
	} else {
		bool s1=0,s2=0; int ans=0; s[mid+1]='1';
		for(int i=1;i<=mid;++i) ans+=(s[i]=='1');
		for(int i=1;i<=mid;++i) s1|=(s[i]=='0'&&s[i+1]=='1');
		for(int i=1;i<=mid;++i) s2|=(s[i]=='1'&&s[i+1]=='0');
		if(s1) printf("%lld\n",m-ans);
		else printf("%lld\n",ans);
	}
	fflush(stdout);
}
signed main(){OIer_WiFi();}