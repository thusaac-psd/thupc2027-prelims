#include <bits/stdc++.h>
#define int long long
#define fir first
#define sec second
using namespace std;
const int N=2005,mod=1e9+7;
int t,n,m,a[N],b[N],mi[N],ans,num,d[N],fa[N],nm[N][N],nm2[N][N],as[N],as2[N],as3[N],as4[N],rt;
int id[N],stk[N],top;
pair<int,int>c[N];
int ans1[N][N],ans2[N][N];
map<int,int>mp;
vector<int>v[N];
void add(int &x,int y){x=(x+y)%mod;}
void dfs(int x,int y,int w,int nw)
{
	if(a[x]==w){if(nw) add(ans,mi[nw-1]);nw++;}
	for(auto i:v[x]) if(i!=y) dfs(i,x,w+1,nw);
}
void dfs(int x,int y,int w)
{
	if(abs(rt-a[x])==w) ans++;
	for(auto i:v[x]) if(i!=y) dfs(i,x,w+1);
}
void dfs(int x,int y)
{
	d[x]=d[y]+1,fa[x]=y;
	for(auto i:v[x]) if(i!=y) dfs(i,x);
}
void dfs2(int x,int y,int w)
{
	if(w==m){as[b[x]]++,stk[++top]=b[x];return;}
	for(auto i:v[x]) if(i!=y) dfs2(i,x,w+1);
}
void dfs3(int x,int y,int w)
{
	for(int i=1;i<=num;i++)
	{
		if(!as4[i]) continue;
		int nw=ans1[i][w];
		if(nw) add(ans,nm[x][nw]*as4[i]-nm2[x][nw]*as2[i]);
		nw=ans2[i][w];
		if(nw) add(ans,nm[x][nw]*as4[i]-nm2[x][nw]*as2[i]);
	}
	for(auto i:v[x]) if(i!=y) dfs3(i,x,w+1);
}
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	mi[0]=1;
	for(int i=1;i<N;i++) mi[i]=mi[i-1]*2%mod;
	cin>>t;
	while(t--)
	{
		cin>>n>>m;ans=num=0,mp.clear();
		for(int i=1;i<=n;i++) v[i].clear();
		for(int x,y,i=1;i<n;i++) cin>>x>>y,v[x].push_back(y),v[y].push_back(x);
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			if(!mp[a[i]]) mp[a[i]]=++num,id[num]=a[i],c[num]={a[i],num};
			b[i]=mp[a[i]];
		}
		sort(c+1,c+num+1);
		dfs(1,0);
		if(m==0)
		{
			for(int i=1;i<=n;i++) dfs(i,0,a[i],0);
			cout<<(ans+n+mod)%mod<<'\n';continue;
		}
		for(int i=1;i<=n;i++) rt=a[i],dfs(i,0,m);ans=ans*(mod+1)/2%mod;ans+=n;
		if(m>0||(abs(m)&1)){cout<<(ans+mod)%mod<<'\n';continue;}
		for(int i=1;i<=num;i++)
		{
			int x=id[i],nw=0,nw2;
			for(int j=1;j<=num;j++) if(c[j].sec==i){nw=j;break;}
			nw2=nw;
			for(int j=1;j<=n;j++)
			{
				while(nw2<=num&&c[nw2].fir<a[i]+j) nw2++;
				if(nw2<=num&&c[nw2].fir==a[i]+j) ans1[i][j]=c[nw2].sec;
				else ans1[i][j]=0;
			}
			nw2=nw;
			for(int j=1;j<=n;j++)
			{
				while(nw2&&c[nw2].fir>a[i]-j) nw2--;
				if(nw2&&c[nw2].fir==a[i]-j) ans2[i][j]=c[nw2].sec;
				else ans2[i][j]=0;
			}
		}
		m=-m/2;
		for(int i=1;i<=n;i++)
		{
			for(int k=1;k<=num;k++) as2[k]=as3[k]=0,as4[k]=1;
			for(auto j:v[i])
			{
				top=0,dfs2(j,i,1);
				for(int x,k=1;k<=top;k++)
				{
					x=stk[k];
					if(as[x])
					{
						as3[x]+=as[x]*as2[x],as2[x]+=as[x];
						as4[x]=as4[x]*(as[x]+1)%mod,as[x]=0;
					}
				}
			}
			for(int k=1;k<=num;k++)
			{
				add(ans,as4[k]-as2[k]-as3[k]-1);
			}
		}
		for(int i=1;i<=n;i++)
		{
			for(int k=1;k<=num;k++) as2[k]=0,as4[k]=1;
			for(auto j:v[i])
			{
				if(j==fa[i]) continue;top=0,dfs2(j,i,1);
				for(int x,k=1;k<=top;k++)
				{
					x=stk[k];
					if(as[x])
					{
						as2[x]+=as[x];
						as4[x]=as4[x]*(as[x]+1)%mod,as[x]=0;
					}
				}
			}
			for(int k=1;k<=num;k++) nm[i][k]=(as4[k]-1)%mod,nm2[i][k]=as2[k];
		}
		for(int i=2;i<=n;i++)
		{
			for(int k=1;k<=num;k++) as2[k]=as3[k]=0,as4[k]=1;
			int nw=fa[i];
			for(auto j:v[nw])
			{
				if(j==i) continue;top=0,dfs2(j,nw,1);
				for(int x,k=1;k<=top;k++)
				{
					x=stk[k];
					if(as[x])
					{
						as3[x]+=as[x]*as2[x],as2[x]+=as[x];
						as4[x]=as4[x]*(as[x]+1)%mod,as[x]=0;
					}
				}
			}
			for(int k=1;k<=num;k++) as4[k]=(as4[k]-1)%mod;
			rt=fa[i],dfs3(i,fa[i],1);
		}
		cout<<(ans+mod)%mod<<'\n';
	}
	return 0;
}