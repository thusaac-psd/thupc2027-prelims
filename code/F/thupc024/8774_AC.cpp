#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ull unsigned long long
#define pii pair<int,int>
#define fir first
#define sec second
#define chmin(a,b) a=min(a,b)
#define chmax(a,b) a=max(a,b)
#define pb push_back
const int inf=0x3f3f3f3f3f3f3f3f;
const int mod=998244353;
int k,n0,a[200010],n,m;
int b[200010]; 
int f[60][60];
vector<int>g[60][60];
vector<array<int,4>>ans;
void solve()
{
	cin>>k;
	n0=k;
	for(int i=1;i<=k;i++)cin>>a[i],b[i]=a[i];
	int p=-1;
	memset(f,0,sizeof(f));
	for(int i=0;i<60;i++)for(int j=0;j<60;j++)g[i][j].clear();
	ans.clear();
	n=m=0; 
	for(int i=1;i<=k;i++)
	{
		int x=0,y=0;
		while(a[i]%2==0)x++,a[i]/=2;
		while(a[i]%3==0)y++,a[i]/=3;
		if(p==-1)p=a[i];
		else if(p!=a[i])
		{
			cout<<"No\n";
			return;
		}
		f[x][y]++;
		g[x][y].pb(i);
		chmax(n,x),chmax(m,y);
	}
//	cout<<"????"<<endl; 
//	for(int i=0;i<=n;i++)
//	{
//		for(int j=0;j<=m;j++)cout<<" "<<f[i][j];
//		cout<<endl;
//	 } 
	for(int i=0;i<n;i++)
	{
		vector<array<int,4>>tmp;
//		cout<<",,i="<<i<<endl;
//		for(int j=0;j<=m;j++)cout<<f[i][j]<<" ";
//		cout<<endl;
		for(int j=m;j>=0;j--)if(f[i][j]&1)
		{
			int r=1;
			for(int k=j-1;~k;k--)
			{
				
				for(int t=1;t<=r;t++)tmp.pb({i,k,i,k+1});
				if(tmp.size()>n0)
				{
					cout<<"No\n";
					return;
				}
//				assert(tmp.size()<=k);
				r*=3;
				if(r<=f[i][k])
				{
					f[i][k]-=r;
					r=0;
					break;
				}
				if(k==0)
				{
					cout<<"No\n";
					return;
				}
				r-=f[i][k];			
				f[i][k]=0;
			}
			f[i][j]++;
			
		}
//		cout<<"after:"<<endl;
//		for(int j=0;j<=m;j++)cout<<f[i][j]<<" ";
//		cout<<endl;
		reverse(tmp.begin(),tmp.end());
		for(auto x:tmp)ans.pb(x);
		tmp.clear(); 
		if(i<n)for(int j=0;j<=m;j++)for(int t=1;t<=f[i][j]/2;t++)f[i+1][j]++,ans.pb({i,j,i+1,j});
//		assert(ans.size()<=k);
	}
	for(int i=0;i<m;i++)
	{
		if(f[n][i]%3)
		{
			cout<<"No\n";
			return;
		}
		for(int t=1;t<=f[n][i]/3;t++)f[n][i+1]++,ans.pb({n,i,n,i+1});
	 } 
//	cout<<",,,,"<<endl; 
	while(f[n][m]>1)
	{
		if(f[n][m]%2==0){for(int t=1;t<=f[n][m]/2;t++)ans.pb({n,m,n+1,m});f[n+1][m]=f[n][m]/2;n++;}
		else if(f[n][m]%3==0){for(int t=1;t<=f[n][m]/3;t++)ans.pb({n,m,n,m+1});f[n][m+1]=f[n][m]/3;m++;}
		else
		{
			cout<<"No\n";
			return;
		}
	}
//	cout<<"Yes"<<'\n'; 
	cout<<"Yes\n"<<ans.size()<<'\n';
	for(auto tmp:ans)
	{
		int x=tmp[0],y=tmp[1],p=tmp[2],q=tmp[3];
//		cout<<"     "<<x<<" "<<y<<" "<<p<<" "<<q<<endl; 
		if(x+1==p)
		{
			int u=g[x][y].back();
			g[x][y].pop_back();
			int v=g[x][y].back();
			g[x][y].pop_back();
//			g[x][y].shrink_to_fit();
			if(u>v)swap(u,v);
			if(b[u]!=b[v])cout<<"!!!!"<<'\n';
			else b[u]*=2;
			cout<<"2 "<<u<<" "<<v<<'\n';
//			cout<<"  ("<<b[u]/2<<" "<<b[v]<<")"<<endl;
			g[x+1][y].pb(u);
		}
		else
		{
			int u=g[x][y].back();
			g[x][y].pop_back();
			int v=g[x][y].back();
			g[x][y].pop_back();
			int w=g[x][y].back();
			g[x][y].pop_back();
//			g[x][y].shrink_to_fit();
			if(u>v)swap(u,v);
			if(v>w)swap(v,w);
			if(u>v)swap(u,v);
			if(b[u]!=b[v]||b[v]!=b[w])cout<<"!!!!"<<'\n';
			else b[u]*=3;
			cout<<"3 "<<u<<" "<<v<<" "<<w<<'\n';
//			cout<<"  ("<<b[u]/3<<" "<<b[v]<<" "<<b[w]<<")"<<endl;
			g[x][y+1].pb(u);
		}
//		cout<<"tttt"<<endl; 
	} 
//	cout<<",,,"<<endl; 
}
signed main()
{
//	freopen("test.in","r",stdin);
//	freopen("test.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int t;
	cin>>t;
	while(t--)solve();
	return 0;
}
