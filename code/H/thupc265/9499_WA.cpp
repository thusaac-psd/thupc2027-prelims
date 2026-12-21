#include<bits/stdc++.h>
#define int long long
#define pb push_back
#define pii pair<int,int>
#define il inline
#define re register
#define fs first
#define sc second
using namespace std;
il int read()
{
	re int x=0;
	re int ff=1;
	re char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')
			ff=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*ff;
}
const int N=2e6+6;
int t,n,a[N];
signed main()
{
	t=read();
	while(t--){
		n=read();
		re int mn=1e9,mn_=1e9;
		for(re int i=1;i<=n;i++){
			a[i]=read();
			if(abs(a[i])<mn)mn_=mn,mn=abs(a[i]);
			else mn_=min(mn_,abs(a[i]));
		}
		if(n==1){
			printf("%lld\n",abs(a[1]));
			continue;
		}
		re int awa=mn+mn_;
		for(re int i=1;i<n;i++){
			re int u=read(),v=read();
			awa+=abs(a[u]-a[v]);
		}
		printf("%lld\n",(awa+1)/2);
	}
	return 0;
}
