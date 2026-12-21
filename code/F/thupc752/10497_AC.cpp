#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
typedef pair<int,int> pii;
#define mkp make_pair
#define fi first
#define se second
#define pb emplace_back

namespace kanade
{
	uint8_t buf[1<<20],*p1,*p2;
	#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?EOF:*p1++) 
	
	ll read()
	{
		ll ans=0,fs=1;
		char ch=getchar();
		while(ch<'0'||ch>'9')
		{
			if(ch=='-')fs=-1;
			ch=getchar();
		}
		while(ch>='0'&&ch<='9')
		{
			ans=ans*10+ch-'0';
			ch=getchar();
		}
		return ans*fs;
	}
	
	ll R[130][130],Q[130][130];
	ll A[200010];
	ll now;
	int x,y;
	void fj(ll a)
	{
		x=0,y=0;
		while(a%2==0)
		{
			x++;
			a/=2;
		}
		while(a%3==0)
		{
			y++;
			a/=3;
		}	
		now=a; 
	}
	
	ll mi2[110],mi3[110],inv2[110];
	void init(int n,int m)
	{
		mi2[0]=mi3[0]=1;
		for(int i=1;i<=n;i++)mi2[i]=2ll*mi2[i-1];
		for(int i=1;i<=m;i++)mi3[i]=3ll*mi3[i-1];
		inv2[0]=1;
		for(int i=1;i<=n;i++)inv2[i]=(inv2[i-1]+inv2[i-1]%2*mi3[m])/2;
	}
	
	vector<int>id[110][110];
	int op[400010][5];
	int ans=0;
	void merge(int k,int x,int y,int tx,int ty)
	{
		op[++ans][0]=k;
		int mn=1e9;
		for(int i=1;i<=k;i++)
		{
			op[ans][i]=id[x][y].back();
			mn=min(mn,op[ans][i]); 
			id[x][y].pop_back();
		}
		id[tx][ty].pb(mn);
	}

	int main()
	{
		int t=read();
		while(t--)
		{
			int n=read();
			ll o=0;
			ll sum=0;
			for(int i=0;i<=64;i++)
			{
				for(int j=0;j<=64;j++)Q[i][j]=R[i][j]=0,id[i][j].clear();
			}
			int ma=0,mb=0;
			for(int i=1;i<=n;i++)
			{
				A[i]=read();
				now=0;
				fj(A[i]);
				if(i==1)o=now;
				else if(o!=now)o=-1;
				if(o!=-1)Q[x][y]+=A[i]/o;
				ma=max(ma,x),mb=max(mb,y);
				id[x][y].pb(i);
			}
			if(o==-1)
			{
				cout<<"No\n";
				continue;
			}
			for(int i=1;i<=n;i++)A[i]/=o,sum+=A[i];
			fj(sum);
			if(now>1||x<ma||y<mb)
			{
				cout<<"No\n";
				continue;
			}
			int N=x,M=y;
			init(N,M);
			//cout<<N<<' '<<M<<endl;
			for(int i=0;i<=N;i++)
			{
				for(int j=0;j<=M;j++)
				{
					if(i)Q[i][j]+=Q[i-1][j];
					if(j)Q[i][j]+=Q[i][j-1];
					if(i&&j)Q[i][j]-=Q[i-1][j-1];
				}
			}
			for(int i=N-1;i>=0;i--)
			{
				for(int j=0;j<M;j++)
				{
					ll xz=(j)?R[i][j-1]:0;
					xz=max(xz,Q[i][j]-Q[i+1][j]+R[i+1][j]);
					ll m=mi3[j+1],knd=mi2[i+1]*m;
			//		cout<<i<<' '<<j<<' '<<m<<' '<<knd<<endl;
					ll r=(i128)Q[i][j]*inv2[i+1]%m*mi2[i+1];
					if(r<xz)r+=(xz-r+knd-1)/knd*knd;
					if(r>Q[i][j])
					{
						o=-1;
						break;
					}
					R[i][j]=r;
				}
				R[i][M]=Q[i][M];
			}
			if(o<0)
			{
				cout<<"No\n";
				continue;
			}
			cout<<"Yes\n";
			ans=0;
			for(int i=0;i<=N;i++)
			{
				for(int j=0;j<=M;j++)
				{
					if(i<N)
					{
						ll low=(j)?R[i][j-1]:0;
						ll p=R[i][j]-low;
						p/=(mi2[i+1]*mi3[j]);
						while(p--)merge(2,i,j,i+1,j);
					}
					if(j<M)
					{
						ll low=(i)?(Q[i-1][j]-R[i-1][j]):0;
						ll p=Q[i][j]-R[i][j]-low;
						p/=(mi2[i]*mi3[j+1]);
						while(p--)merge(3,i,j,i,j+1);
					}
				}
			}
			cout<<ans<<'\n';
			for(int i=1;i<=ans;i++)
			{
				cout<<op[i][0];
				for(int j=1;j<=op[i][0];j++)cout<<' '<<op[i][j];
				cout<<'\n';
			}
		}
		return 0;
	}
}

int main()
{
//	freopen(".in","r",stdin);
//  freopen(".out","w",stdout);
	kanade::main();
	return 0;
}
