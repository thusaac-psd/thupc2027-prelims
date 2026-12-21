#include<bits/stdc++.h>
#include<filesystem>
using namespace std;
typedef long long ll;
ll read() {
	ll x=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9') {
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')x=x*10+c-'0',c=getchar();
	return x*f;
}
namespace tokido_saya {
	#define fi first
	#define sc second
	typedef pair<int,int> pi;
	const int maxn=2e5+5;
	struct node
	{
		int x,y,z;
		node(){}
		node(int x,int y,int z)
		{
			this->x=x,this->y=y,this->z=z;
		}
	}b[maxn];
	ll a[maxn],cnt[64][40];
	int n,T,m2[64][40],m3[64][40],bc;
	pi p[maxn],all;
	ll gcd(ll x,ll y)
	{
		if(!y)return x;
		return gcd(y,x%y);
	}
	vector<int> id[64][40];
	int main(){
		T=read();
		while(T--)
		{
			n=read(),bc=0;
			ll g=0,sum=0;
			memset(cnt,0,sizeof(cnt)),memset(m2,0,sizeof(m2)),memset(m3,0,sizeof(m3));
			for(int i=0;i<64;i++)
				for(int j=0;j<40;j++)id[i][j].clear();
			bool pd=1;
			for(int i=1;i<=n;i++)a[i]=read(),g=gcd(a[i],g),sum+=a[i];
			for(int i=1;i<=n;i++)
			{
				p[i]=pi(0,0),a[i]/=g;
				while(a[i]%2==0)a[i]/=2,p[i].fi++;
				while(a[i]%3==0)a[i]/=3,p[i].sc++;
				if(a[i]!=1)
				{
					pd=0;
					break;
				}
				id[p[i].fi][p[i].sc].push_back(i);
			}
			sum/=g,all=pi(0,0);
			while(sum%2==0)sum/=2,all.fi++;
			while(sum%3==0)sum/=3,all.sc++;
			if(!pd)
			{
				puts("No");
				continue;
			}
			sort(p+1,p+n+1),reverse(p+1,p+n+1),cnt[all.fi][all.sc]=1;
			int i=1;
			for(int k=p[1].fi;k>=0&&pd;k--)
			{
				for(int i=all.fi;i>k;i--)
					for(int j=0;j<=all.sc;j++)m2[i][j]+=cnt[i][j],cnt[i-1][j]+=cnt[i][j]*2,cnt[i][j]=0;
//					puts("------");
//				for(int i=0;i<=all.fi;i++)
//					for(int j=0;j<=all.sc;j++)cout<<cnt[i][j]<<" \n"[j==all.sc];
				for(;p[i].fi==k&&i<=n;i++)
				{
					int np=p[i].sc;
					while(!cnt[k][np]&&np<=all.sc)np++;
					if(np>all.sc)
					{
						pd=0;
						break;
					}
					while(np>p[i].sc)m3[k][np]++,cnt[k][np]--,cnt[k][np-1]+=3,np--;
					cnt[k][p[i].sc]--;
//					cout<<p[i].fi<<' '<<p[i].sc<<"*\n";
//					for(int i=0;i<=all.fi;i++)
//					for(int j=0;j<=all.sc;j++)cout<<cnt[i][j]<<" \n"[j==all.sc];
//					for(int i=0;i<=all.fi;i++)
//					for(int j=0;j<=all.sc;j++)cout<<m2[i][j]<<" \n"[j==all.sc];
//					for(int i=0;i<=all.fi;i++)
//					for(int j=0;j<=all.sc;j++)cout<<m3[i][j]<<" \n"[j==all.sc];
				}
			}
			if(!pd)
			{
				puts("No");
				continue;
			}
			puts("Yes");
			for(int i=0;i<=all.fi;i++)
				for(int j=0;j<=all.sc;j++)
				{
					while(m2[i][j]--)
					{
						int x=*id[i-1][j].rbegin();
						id[i-1][j].pop_back();
						int y=*id[i-1][j].rbegin();
						id[i-1][j].pop_back();
						id[i][j].push_back(min(x,y)),b[++bc]=node(x,y,0);
					}
					while(m3[i][j]--)
					{
						int x=*id[i][j-1].rbegin();
						id[i][j-1].pop_back();
						int y=*id[i][j-1].rbegin();
						id[i][j-1].pop_back();
						int z=*id[i][j-1].rbegin();
						id[i][j-1].pop_back();
						id[i][j].push_back(min(min(x,y),z)),b[++bc]=node(x,y,z);
					}
				}
			cout<<bc<<'\n';
			for(int i=1;i<=bc;i++)
				if(b[i].z)cout<<"3 "<<b[i].x<<' '<<b[i].y<<' '<<b[i].z<<'\n';
				else cout<<"2 "<<b[i].x<<' '<<b[i].y<<'\n';
		}
		return 0;
	}
}
int main() {
	return tokido_saya::main();
}

