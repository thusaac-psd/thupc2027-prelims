#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll t,n,m,k,sum,ans,a[200005];
ll cnt[105][105],f[105],qp[105];
ll g[105][105][2];
vector<ll> w[105][105];
void szzakioi()
{
	ans=0;
	for(int i=0;i<=70;i++)
		for(int j=0;j<=70;j++)
		{
			w[i][j].clear();
			cnt[i][j]=0;g[i][j][0]=0;g[i][j][1]=0;
		}
	for(int i=0;i<=70;i++) f[i]=0;
	scanf("%lld",&n);
	for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
	sum=0;
	for(int i=1;i<=n;i++) sum+=a[i];
	for(int i=1;i<=n;i++)
		if(sum%a[i]!=0){printf("No\n");return;}
	k=a[1];
	while(k%2==0) k/=2;
	while(k%3==0) k/=3;
	for(int i=1;i<=n;i++)
	{
		ll x=0,y=0;
		while(a[i]%2==0) a[i]/=2,x++;
		while(a[i]%3==0) a[i]/=3,y++;
		if(a[i]!=k){printf("No\n");return;}
		cnt[x][y]++;w[x][y].push_back(i);
		//printf("(%lld,%lld)\n",x,y);
	}
	n=0;m=0;
	while(sum%2==0) sum/=2,n++;
	while(sum%3==0) sum/=3,m++;
	if(sum!=k){printf("No\n");return;}
	qp[0]=1;for(int i=1;i<=m;i++) qp[i]=qp[i-1]*3;
	f[m]=1;
	for(int i=n;i>=0;i--)
	{
		ll lst=m;
		for(int j=m;j>=0;j--)
		{
			//cerr<<i<<' '<<j<<endl;
			if(f[j]) lst=j;
			while(cnt[i][j])
			{
				if(!f[lst]){printf("No\n");return;}
				//printf("%d:%lld->%d\n",i,lst,j);
				while(lst>j) f[lst]--,lst--,f[lst]+=3,g[i][lst][1]++;
				ll tt=min(cnt[i][j],f[j]);
				f[j]-=tt;cnt[i][j]-=tt;
				while(lst<m&&!f[lst]) lst++;
			}
		}
		if(i>0) for(int j=m;j>=0;j--) g[i-1][j][0]+=f[j],f[j]*=2;
		//for(int j=0;j<=m;j++) printf("%lld ",f[j]);
		//printf("\n");
	}
	//cerr<<"HERE\n";
	for(int i=0;i<=m;i++)
		if(f[i]){printf("No\n");return;}
	printf("Yes\n");
	for(int i=0;i<=n;i++)
		for(int j=0;j<=m;j++) ans+=g[i][j][0]+g[i][j][1];
	printf("%lld\n",ans);
	for(int i=0;i<=n;i++)
		for(int j=0;j<=m;j++)
		{
			//cerr<<i<<','<<j<<':'<<g[i][j][0]<<' '<<g[i][j][1]<<'\n';
			while(g[i][j][0]--)
			{
				ll A=w[i][j].back();
				w[i][j].pop_back();
				ll B=w[i][j].back();
				w[i][j].pop_back();
				if(A>B) swap(A,B);
				w[i+1][j].push_back(A);
				printf("2 %lld %lld\n",A,B);
			}
			while(g[i][j][1]--)
			{
				ll A=w[i][j].back();
				w[i][j].pop_back();
				ll B=w[i][j].back();
				w[i][j].pop_back();
				ll C=w[i][j].back();
				w[i][j].pop_back();
				if(A>B) swap(A,B);
				if(B>C) swap(B,C);
				if(A>B) swap(A,B);
				w[i][j+1].push_back(A);
				printf("3 %lld %lld %lld\n",A,B,C);
			}
		}
}
int main()
{
	scanf("%lld",&t);
	while(t--) szzakioi();
	return 0;
}