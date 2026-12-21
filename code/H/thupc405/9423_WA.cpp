#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

ll n,a[2000009],ans=0,deg[2000009]; 

signed main()
{
	ll T; scanf("%lld",&T);
	while(T--)
	{
		memset(a,0,sizeof a);
		memset(deg,0,sizeof deg);
		cin>>n; ans=0; 
		for(int i=1;i<=n;i++)
			scanf("%lld",&a[i]),ans+=llabs(a[i]);
		for(int i=1;i<n;i++)
		{
			ll u,v;
			scanf("%lld %lld",&u,&v);
			deg[u]++,deg[v]++;
			if(a[u]*a[v]>0) ans-=min(llabs(a[u]),llabs(a[v]));
		}
		bool flag=false;
		for(int i=1;i<=n;i++)
			if(a[i]==0&&deg[i]>0)
			{
				flag=true;
				break;
			}
		if(flag&&n>1) ans--;
		if(ans<0) ans=0;
		printf("%lld\n",ans);
	}
	return 0;
 } 